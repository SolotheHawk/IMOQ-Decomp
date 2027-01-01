# shared by the tool scripts
# -h: a script's header comment is its manual (variants also has a format, described in its C program)
if [ "$1" = -h ]; then
  awk 'NR > 1 { if (!/^#/) exit; sub(/^# ?/, ""); print }' "$0"
  case $0 in */variants) sed -n '/^ \* SPEC/,/^ \*\//{/^ \*\//d; s/^ \* \?//; p}' "$(dirname "$0")/../src/variants.c";; esac
  exit 0
fi
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
OD=$ROOT/tools/binutils/mips-ps2-decompals-objdump
FT=$ROOT/config/functions.tsv
cd "$ROOT"
# the disc the retail side is read from: the American one, or with DISC=jp1, jp2 or jp3 a Japanese one (tools/scripts/sister),
# whose ELF is in iso/$DISC, and whose function table is made here from its own debug info; or with DISC=mutation, outbreak or
# quarantine another game of the series, whose tables `port` deduced (`disasm`, `xref`)
ELF=iso/SLUS_202.67 PRGS=iso/DATA XREF=build/xref.tsv BASE=$((0x400800))
case $DISC in '') ;; mutation|outbreak|quarantine)
  ELF=$(ls "iso/$DISC"/SLUS_* 2>/dev/null | head -1) PRGS=iso/$DISC/DATA XREF=build/$DISC/xref.tsv FT=$ROOT/config/$DISC/functions.tsv
  [ -n "$ELF" ] && [ -s "$FT" ] || { echo "no program in iso/$DISC, or no $FT" >&2; exit 2; }
  BASE=$(($(od -An -tu4 -j8 -N4 "$PRGS/GCMN.PRG"))) ;;   # one address for all its overlays
*)
  ELF=$(ls "iso/$DISC"/SLPS_* 2>/dev/null | head -1) PRGS=iso/$DISC/DATA XREF=build/$DISC/xref.tsv FT=$ROOT/build/$DISC/functions.tsv
  [ -n "$ELF" ] || { echo "no program in iso/$DISC" >&2; exit 2; }
  if [ ! -s "$FT" ] || [ "$FT" -ot "$ELF" ] || [ "$FT" -ot tools/build/functable ]; then
    mkdir -p "build/$DISC"
    tools/build/dwarf1 units "$ELF" > "build/$DISC/units.tsv" && tools/build/functable "$ELF" "build/$DISC/units.tsv" /dev/null > "$FT.tmp" 2>/dev/null
    [ -s "$FT.tmp" ] && mv "$FT.tmp" "$FT" || { echo "no function table for $DISC" >&2; exit 2; }
  fi
  BASE=$((16#$("$ROOT/tools/binutils/mips-ps2-decompals-readelf" -S -W "$ELF" | sed -nE "s/.* gcmn\.prg +[A-Z]+ +([0-9a-f]+) .*/\1/p"))) ;;
esac
# the file a unit is compiled in: itself, or the one that includes it (config/groups.tsv)
host_of() { awk -F'\t' -v u="$1" '$1 == u { h = $2 } END { print h ? h : u }' "$ROOT/config/groups.tsv"; }
# every file of a unit's group, the including one first; the unit alone if it has no group
group_of() { awk -F'\t' -v h="$(host_of "$1")" 'BEGIN { print h } $2 == h && !/^#/ { print $1 }' "$ROOT/config/groups.tsv"; }
# unit path (source/area01.cpp, source/sndSYS.CPP, source/mwUtils_PS2.c) -> path of the object that holds it
obj_of() { local u; u=$(host_of "$1"); echo "build/obj/${u%.*}.o"; }
# the same unit's object with its parked bodies in (`match -n`)
parked_obj_of() { local o; o=$(obj_of "$1"); echo "${o/build\/obj\//build/parked/}"; }
# is SYMBOL parked in UNIT (under #ifdef NON_MATCHING)?
is_parked() { grep -qE "^#ifdef NON_MATCHING // [0-9a-f]+ $2([^A-Za-z0-9_]|\$)" "src/$1"; }
# every unit with a parked function
parked_units() { (cd "$ROOT/src" && grep -rl '^#ifdef NON_MATCHING // ' --include='*.cpp' --include='*.CPP' --include='*.c' . | sed 's|^\./||' | sort); }
# every source file and header (one unit is spelled .CPP)
source_files() { find include src -name '*.h' -o -name '*.cpp' -o -name '*.CPP' -o -name '*.c' | sort; }
# SYMBOL's row of config/functions.tsv as UNIT can produce it: its own, or a merged inline copy's or a header's
func_row() { awk -F'\t' -v u="$1" -v s="$2" '$7 == s && ($4 == u || $4 == "?" || $4 ~ /\.h$/) { print; exit }' "$FT"; }
# the engine headers' precompiled header (Makefile, PCH), and the command that makes it
PCH=build/mwcc/engine.mch
# for another game of the series (`game_setup GAME`) both, and the objects, are that build's
GAME_ARG=
game_setup() { GAME_ARG=GAME=$1; PCH=build/$1/engine.mch; }
pch_cmd() { make $GAME_ARG -n -W include/system/engine.pch $PCH 2>/dev/null | grep -m1 -F -- "-precompile $PCH"; }
# the command that compiles UNIT into OBJECT, as the Makefile runs it, without its "-o OBJECT"; the header it needs is made first
compile_cmd() { local c; make $GAME_ARG -s $PCH >&2; c=$(make $GAME_ARG -n -W "src/$1" "$2" 2>/dev/null | grep -m1 -E "^tools/bin/wibo .* -o $2\$"); echo "${c% -o *}"; }
# half the CPUs, for work side by side: lanes build beside this checkout
HALF=$(( ($(nproc) + 1) / 2 ))
# the longest a search runs on a lane-* branch: a worker's prompt cache lasts 5 minutes, so a longer wait makes it pay for
# its whole context again (uninit has the same number)
LANE_SECS=200
# how far a function is from retail, from fcheck's line for it: the unpaired words, else the differing ones, 0 for a match
distance() { awk '$1 == "MATCH" { print 0 } $1 == "DIFF" { n = $3; if (match($0, /[0-9]+ unpaired/)) n = substr($0, RSTART) + 0; print n }'; }
# the same for the stall limit: `s` after the count when the size differs from retail's (tools/src/stall.c)
stall_words() { local l; read -r l; echo "$(distance <<< "$l")$([[ $l != *'size differs'* ]] || echo s)"; }
# a unit's flags (config/flags.tsv; the including file's for a file compiled inside another)
flags_of() { awk -F'\t' -v u="$(host_of "$1")" '$1 == u { print $2; exit }' "$ROOT/config/flags.tsv"; }
# readelf's symbol table of an ELF or object, one field per column: a processor-specific binding prints as three
# words ("<processor specific>: 13", weak inlines), which would shift every column after it
sym_table() { "$ROOT/tools/binutils/mips-ps2-decompals-readelf" -s -W "$1" | sed 's/<[^>]*>: *[0-9]*/PROC/'; }
# retail relocations as "overlay<tab>address<tab>type<tab>symbol[+addend]" rows (build/xref.tsv, made once
# from the ELF's .rel<section> tables; overlay names as in config/functions.tsv)
xref_table() {
  local x=$XREF n=build/$DISC/names.tsv
  case $DISC in mutation|outbreak|quarantine)   # no relocations: what each word refers to is worked out from its address
    [ -s "$n" ] || tools/scripts/port "$DISC" > /dev/null || exit 2   # port makes the names from its matches
    if [ ! -s "$x" ] || [ "$n" -nt "$x" ] || [ "$FT" -nt "$x" ] || [ tools/build/port -nt "$x" ]; then
      tools/build/port check -x -N "$n" "$ELF" "$PRGS" "$FT" > "$x.$$" && mv "$x.$$" "$x" || exit 2
    fi
    echo "$x"; return ;;
  esac
  if [ ! -s "$x" ] || [ "$x" -ot "$ELF" ]; then
    mkdir -p "${x%/*}"
    "$ROOT/tools/binutils/mips-ps2-decompals-readelf" -r -W "$ELF" | awk '
      /^Relocation section/ { s = $3; gsub(/\x27/, "", s); sub(/^\.rel/, "", s); sub(/\.prg$/, "", s); next }
      s != "" && $1 ~ /^[0-9a-f]+$/ && $3 ~ /^R_MIPS_/ { n = $5; if ($6 != "") n = n $6 $7; print s "\t" $1 "\t" $3 "\t" n }' > "$x.tmp" &&
      mv "$x.tmp" "$x"
  fi
  echo "$x"
}
# a hash of one function's compiled code and relocations in an object: the stall limit counts a round only
# when it changes (tools/src/stall.c)
code_hash() { "$OD" -dr -z --disassemble="$2" "$1" | grep -E '^ +[0-9a-f]+:' | md5sum | cut -c1-32; }
# a hash of one parked function's source, its #ifdef line (the park note) left out; empty if it isn't parked
body_hash() { # UNIT SYMBOL
  awk -v s="$2" '/^#ifdef NON_MATCHING \/\/ /{ x = $5; sub(/:$/, "", x); p = (x == s); next } p && /^#endif/{ exit } p' "src/$1" |
    md5sum | sed 's/ .*//; s/^d41d8cd98f00b204e9800998ecf8427e$//'
}
# record one compile of a function for the stall limit (WORDS: its `stall_words`); prints the STALL notice and returns 3 when stalled
stall_record() { # OBJ SYMBOL WORDS [BODY]
  [ -x tools/build/stall ] || return 0   # a fresh checkout before `make tools`: nothing to record
  if [ "$3" = 0 ]; then tools/build/stall clear "$2"; return 0; fi
  tools/build/stall record "$2" "$3" "$(code_hash "$1" "$2")" ${4:+"$4"} >/dev/null
  # only exit 3 is a stall; a tool error never withholds a diff
  [ $? = 3 ] && { tools/build/stall check "$2"; return 3; }
  return 0
}
# one function's instructions, one per line, for tools/build/align: "op<tab>operands", branch targets as an offset from
# the function's start on both sides (retail's disassembly prints absolute addresses, an object's its own offsets), so a
# branch whose word matches reads the same; a relocated one followed by "  <- TYPE symbol" (-p: not on the compiled side)
retail_text() { # SYMBOL OVERLAY ADDR
  tools/scripts/disasm "$1" "$2:$3" | awk -v base=$((16#$3)) '/^ +[0-9a-f]+:\t/{sub(/^ *[0-9a-f]+:\t[0-9a-f]+ \t/,"")
    if (match($0, /(0x)?[0-9a-f]+ <[^>]*>|0x[0-9a-f]+$/)) { t = substr($0, RSTART, RLENGTH); sub(/ <.*/, "", t); sub(/^0x/, "", t)
      v = strtonum("0x" t); if (v >= base && v < base + 0x100000) $0 = substr($0, 1, RSTART - 1) sprintf("+0x%x", v - base) substr($0, RSTART + RLENGTH) }
    print}'
}
compiled_text() { # [-p] OBJ SYMBOL
  local plain=; [ "$1" = -p ] && { plain=1; shift; }
  "$OD" -d -z --disassemble="$2" "$1" | awk '/^ +[0-9a-f]+:\t/{sub(/^ *[0-9a-f]+:\t[0-9a-f]+ \t/,"")
    if (match($0, /[0-9a-f]+ <[^>+]*(\+0x[0-9a-f]+)?>/)) { t = substr($0, RSTART, RLENGTH); off = "+0x0"
      if (match(t, /\+0x[0-9a-f]+/)) off = substr(t, RSTART, RLENGTH); m = $0; i = index(m, t)
      if (t !~ /^0 </ || off != "+0x0") $0 = substr(m, 1, i - 1) off substr(m, i + length(t)) }
    print}' |
    if [ -n "$plain" ]; then cat; else paste -d'\0' - <("$OD" -dr -z --disassemble="$2" "$1" | awk '/^\t+[0-9a-f]+: R_MIPS_/ { r[n] = r[n] "  <- " $2 " " $3; next } /^ +[0-9a-f]+:\t/ { n++ } END { for (i = 1; i <= n; i++) print r[i] }'); fi
}
# the second witness: Vol. 1 and 2 on the Japanese discs were built by an older CodeWarrior than ours, close to the pinned 2.4
# (001213). Our source compiled by 2.4 gives their code, but for how ra is saved, wherever the two games' source is the same
# (tools/scripts/sister -c, variants -j). Vol. 2 is the nearer one; WITNESS=jp1 asks Vol. 1
WITNESS=${WITNESS:-$([ -d "$ROOT/iso/jp2" ] && echo jp2 || echo jp1)}
OLDCC=compilers/mwcps2-2.4-001213/mwccps2.exe
# (it can't read our compiler's precompiled header: the unit's own includes give it the same text)
old_cmd() { sed -E "s,[^ ]*/mwccps2[^ ]*\.exe,$OLDCC,; s, -include [^ ]*\.mch,," <<< "$1"; }
# the witness's code beside an object's: `align`'s rows (-c N), or the words that differ alone; nothing if it lacks the function
witness_align() { # [-c N] OBJ SYMBOL
  local n= w row; [ "$1" = -c ] && { n=$2; shift 2; }
  [ -s "$1" ] || { echo "the older compiler refuses this unit"; return 1; }
  row=$(DISC=$WITNESS; source "$ROOT/tools/scripts/common.sh"; awk -F'\t' -v s="$2" '$7 == s { print $1, $2; exit }' "$FT")
  [ -n "$row" ] || return 1
  w=$(mktemp -d)
  ( export DISC=$WITNESS; retail_text "$2" $row ) > "$w/r"
  compiled_text "$1" "$2" | sed -E 's/^([ls])q([ \t]+)ra,/\1d\2ra,/' > "$w/c"
  if [ -n "$n" ]; then tools/build/align -c "$n" "$w/r" "$w/c"
  else tools/build/align -c 0 "$w/r" "$w/c" | sed -nE 's/^aligned.*: ([0-9]+) words changed, ([0-9]+) only in retail, ([0-9]+) only compiled, ([0-9]+) branch.*/\1 \2 \3 \4/p' | awk '{ print $1 + $2 + $3 + $4 }'; fi
  rm -r "$w"
}
# a function's locals as retail's debug info lists them, the last declared first (build/retail-locals.tsv: file,
# symbol, declaration, made once), and how many of an object's have to move to stand in that order
retail_locals() { # UNIT SYMBOL
  local t=build/retail-locals.tsv
  [ -s $t ] && [ $t -nt tools/build/dwarf1 ] || { tools/build/dwarf1 locals iso/SLUS_202.67 > $t.$$ && mv $t.$$ $t; }
  awk -F'\t' -v c="${1##*/}" -v s="$2" '$1 == c && $2 == s && $3 != "" { print $3 }' $t
}
out_of_order() { # OBJ SYMBOL LIST
  tools/build/dwarf1 locals "$1" 2>/dev/null | awk -F'\t' -v s="$2" 'FNR == NR { r[++n] = $0; next } $2 == s && $3 != "" { o[++m] = $3 }
    END { for (i = 1; i <= n; i++) for (j = 1; j <= m; j++) { a = l[i-1, j]; b = l[i, j-1]; l[i, j] = r[i] == o[j] ? l[i-1, j-1] + 1 : a > b ? a : b }
          print m - l[n, m] }' "$3" -
}
# the wall's class (wall-identifier skill, routing order: call set, control flow, register/schedule, referent), from both sides' text
# (`retail_text` or `compiled_text`, the left one with its relocations) and the compiled object
wall_class() { # LEFT RIGHT OBJ SYMBOL
  local C; C=$(mktemp)
  "$OD" -dr -z --disassemble="$4" "$3" | awk '/R_MIPS_26/ { print $NF }' | sort > "$C"
  awk -v cf="$C" '
  function cnt(f, side,   l, t) { while ((getline l < f) > 0) {
      if (l ~ /(^|\t)(b|beq|bne|beqz|bnez|blez|bgtz|bltz|bgez|beql|bnel|beqzl|bnezl|blezl|bgtzl|bltzl|bgezl|bc1t|bc1f|bc1tl|bc1fl)\t/) {
        br[side]++; t = 0; if (match(l, /\+0x[0-9a-f]+/)) t = strtonum(substr(l, RSTART + 1, RLENGTH - 1))
        to[side, br[side]] = t }
      # where each control instruction sits, to name a branch target by the control instructions before it
      if (l ~ /(^|\t)(b[a-z0-9]*|j|jr|jal|jalr)(\t|$)/) at[side, ++nc[side]] = n[side] * 4
      if (l ~ /(^|\t)jr\tra/) ret[side]++
      if (l ~ /(^|\t)addiu\tsp,sp,-/ && !(side in fr)) { fr[side] = l; sub(/.*,-/, "", fr[side]) }
      if (side == "L" && l ~ /<- R_MIPS_26 /) { c = l; sub(/.*<- R_MIPS_26 /, "", c); calls["L"] = calls["L"] c "\n" }
      n[side]++ } }
  function moved(   i, a, b) { for (i = 1; i <= br["L"]; i++) { a = block("L", to["L", i]); b = block("R", to["R", i])
      if (a != b) return "branch " i " of " br["L"] " lands elsewhere: retail +" sprintf("0x%x", to["L", i]) ", compiled +" sprintf("0x%x", to["R", i]) }
    return "" }
  # the block a target lands in: how many branches, jumps and calls come before it. Inserted or reordered
  # straight-line words do not change it
  function block(side, t,   i, k) { k = 0; for (i = 1; i <= nc[side]; i++) if (at[side, i] < t) k++; return k }
  BEGIN { cnt(ARGV[1], "L"); cnt(ARGV[2], "R"); while ((getline l < cf) > 0) calls["R"] = calls["R"] l "\n"
    split(calls["L"], a, "\n"); split(calls["R"], b, "\n"); asort(a); asort(b); la = ""; lb = ""
    for (i in a) if (a[i] != "") la = la " " a[i]; for (i in b) if (b[i] != "") lb = lb " " b[i]
    # one sorted list per side, compared as text
    nla = split(la, A, " "); nlb = split(lb, B, " "); asort(A); asort(B); sa = sb = ""
    for (i = 1; i <= nla; i++) sa = sa A[i] " "; for (i = 1; i <= nlb; i++) sb = sb B[i] " "
    if (sa != sb) cls = "inline/call set (calls differ: retail " nla ", compiled " nlb "): body completeness or an inline boundary"
    else if (br["L"] + 0 != br["R"] + 0 || ret["L"] + 0 != ret["R"] + 0) cls = "control flow (branches " br["L"]+0 "/" br["R"]+0 ", returns " ret["L"]+0 "/" ret["R"]+0 "): a source construct"
    else if ((k = moved()) != "") cls = "control flow (" k "): a source construct"
    else if (n["L"] != n["R"] || fr["L"] != fr["R"]) cls = "register/schedule, size or frame differs (words " n["L"] "/" n["R"] ", frame " (fr["L"] == "" ? 0 : fr["L"]) "/" (fr["R"] == "" ? 0 : fr["R"]) "): types, lifetimes, spills"
    else cls = "register/schedule or referent (same calls, branches, size, frame): source-shape checklist, then permute"
    print "class: " cls }' "$1" "$2"
  rm -f "$C"
}

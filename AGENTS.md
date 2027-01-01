# .hack//Infection (SLUS_202.67): matching decompilation guide

Reconstruct CyberConnect2's original C++ source so that the original compiler emits object code that matches the retail binary byte for
byte, function by function. Correct structure outranks any score, and every function must pass the reader test of `decomp-code-rules`: a
fakematch is not a match. **The goal is the original source, not only its bytes.** A change that keeps the bytes and brings the source closer to
the evidence (line table, local records, the other discs) is progress even when no number moves.

This file takes precedence over the skills' defaults. It says how the project works today: no history, no scores. The long parts are read when needed:

| file | when |
|---|---|
| `docs/compiler-notes.md` | a function differs: look the sign up in its first table, then read that section |
| `docs/rulings.md` | before using, reviewing or revoking a ruling: the full conditions and evidence |
| `tools/scripts/NAME -h` | before the first use of a script: every option, and how to read its output |

## Target

| item | value |
|---|---|
| game | .hack//Infection Part 1, NTSC-U, `SLUS_202.67` (CyberConnect2 / Bandai, August 2002) |
| retail inputs | `iso/SLUS_202.67` (ELF; `main` at 0x100000) and `iso/DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG` |
| overlays | Metrowerks `MWo3` files: the **whole file** loads at 0x400800, header included (0x40 bytes, then 0x40 zeros), so the first function is at 0x400880 |
| size | 5,411 functions: 4,449 game + 45 merged inline copies (the targets: 4,494, 2.82 MB), 1 original assembly, 904 SCE SDK, 12 Metrowerks library |
| original tree | `D:\usr\RpgUS\prog\source\*.cpp` (game) and `...\prog\system\*.cpp` (engine), 198 code units; and `source/dtmenu.cpp`, without debug info (`config/no-debug.tsv`): its name is invented, no locals or lines are recorded, `menu.cpp` is its guide |

**The retail ELF is not stripped.** Its symbol table (mangled C++ names), DWARF 1 debug info (types, members, parameters, locals with their
registers), line tables and relocations are the primary evidence. No original source or SDK header survives: `include/sdk/` is rebuilt
from the debug info.

`crt0.s` (0x100000-0x1000c8) is `ORIGINAL-ASM` and has no rows in `config/functions.tsv`. A C++ unit's function that was written in assembly is
listed with its evidence in `config/original-asm.tsv` (`_SetLWMatrix`), kind `asm`; the orchestrator owns that table. Kinds `sdk` and
`msl` (Metrowerks' library) are linked from the original bytes: not decompiled, not counted.

### The Japanese discs: a second witness

Optional, from the user's own copies: `iso/jp1/` (Vol. 1, `SLPS_251.21`, April 2002), `iso/jp2/` (Vol. 2, `SLPS_251.43`, June 2002), `iso/jp3/`
(Vol. 3, `SLPS_251.58`, September 2002), each the ELF and `DATA/*.PRG`, unstripped like ours. `iso/jp4/` is stripped.

- Vol. 1 and 2 are earlier states of this source built by an older CodeWarrior; Vol. 3 is a later one, by a compiler like ours.
- Compiler 2.4 (001213) gives Vol. 2's code for most functions, so a spelling can be judged by two compilers: one that is exact in ours and
  not in Vol. 2 is probably wrong, **if** the two games' source is the same there. Check that first (`sister`: the same calls, constants, line spacing).
- Vol. 2 is the default of `sister -c`, `sister -m` and `variants -j`; `WITNESS=jp1` before them asks Vol. 1. That 2.4 is their exact build isn't
  proven, and no disc is a target: nothing is counted from them.

## The other games of the series

Mutation (Vol. 2, `SLUS_205.62`), Outbreak (Vol. 3, `SLUS_205.63`) and Quarantine (Vol. 4, `SLUS_205.64`) are later states of this source. One tree
serves all four: Infection is the default build; `make GAME=mutation` compiles the same files into `build/mutation/obj` with `GAME` defined as
the volume. Their program files are in `iso/<game>/`.

- **Mutation is the current work; Infection's clean-up is on hold** (the user, 2026-12-31): its count is complete, and its open leads wait. Outbreak and
  Quarantine gain from Mutation's work and get none of their own yet.
- **Layouts:** Mutation's classes follow the debug info of the Japanese Vol. 3 (`tools/build/dwarf1 type iso/jp3/SLPS_251.58 NAME`), not Vol. 2's. A member no disc
  names is `unk_<offset>`, with Mutation's offset, placed by the code that uses it (`port -d`). What differs only because a disc is Japanese stays as ours
  (save data's `voice` and `strWinMode`, the name entry, the memory card texts).
- **After any change to shared source or a header, no other game may lose a match** (`port all`; `lane merge` tests it). Such a loss is evidence:
  Outbreak and Quarantine were built by another compiler, so a spelling exact here that breaks a match there is probably not the original's, and one that
  makes a function match there is confirmed.
- **What only the overseas games have** (Vol. 3's debug info doesn't show it): 21 characters with a record (`SPC_NUM`), the last three in a second save object, `saveDataEx`,
  reached through `ccSaveData`'s accessors; and a dungeon of 15 levels, so `DUNGEON` makes its tables per level (`LEVEL_NUM`). Use those names, not the numbers.
- They are stripped: `port -t GAME` names their functions by likeness, into `config/<game>/functions.tsv` (generated). A name is a deduction.
  Our names for functions no disc names are in `config/<game>/names.tsv`, by hand.
  A match means that every word agrees and every use of a name leads to one address in the whole game. **It says nothing about the tables the function reads:**
  `port` lists the data objects that differ on `DATA` lines, and `lane merge` refuses a new one; a `LONGER` line is a lead that the game added elements.
- **Evidence for a function of Mutation's:** Vol. 3's debug info: `sister -l jp3 SYMBOL` (locals, blocks, line spacing), `DISC=jp3 disasm SYMBOL`, and `census -g mutation` (after a match: a local that no disc records). Where Vol. 3 has the
  same size, its source is most likely the same too, texts apart. An open function stays in the default build, where Infection needs it; its measured note goes in the findings file, not in a park note.
- Compilers: Mutation has Infection's; Outbreak and Quarantine `mwcps2-3.0b38-030307`, unpatched and without the precompiled engine headers, so a
  header that lacks an `#include` fails only there. `system/libcc3d.cpp` isn't compiled for those two (an asm helper's `$t0`, `$t1`).
- Source that differs is written `#if GAME >= 2`, as little as needed; Infection's build leaves `GAME` undefined.
- The UNINIT-TABLE and HELPER-REGS rulings cover the other games too. Mutation is built with Infection's tables and its own, `config/mutation/uninit/` (a row replaces
  Infection's for that function) and `config/mutation/helper-regs.tsv`: `uninit -g mutation`, `helperregs -g mutation`. Sign for the first: `port -d` shows
  the same words in another order. Run one such search at a time: a row written rebuilds the headers the others read. The later two games' compiler has no patched copy.

## Skills

| skill | when | here |
|---|---|---|
| `matcher` | reconstructing a function or unit; "Finish the source" after each match | Workflow below; its near-duplicate pass is `clones` |
| `decomp-code-rules` | writing or reviewing any source | `rules` checks the [match] subset, `census` the locals; the reader test is a person's (or reviewer's) job |
| `wall-identifier` | a function stalls below exact | referents first: when `diff` marks only relocated words, the target is wrong, not the code. `diff`'s last line names the class |
| `helper-recovery` | an argument loaded early, a stand-in helper, a value with no recorded local, a `MATCH-PENDING` body | restore the inline in its class's header, invented name marked |
| `permute` | only a diagnosed register/schedule residue | a candidate is re-applied to the real source and rechecked |
| `orchestrator` | planning lanes, launching workers, merging | Lanes below |
| `native-platform-porting`, `port-parity-verification` | porting the finished source | not used while matching, and no reason to change matched source |

## Toolchain

- **Compiler:** decomp.me's `mwcps2-3.0.1-020123` (CodeWarrior PS2 3.0.1, 2002-01-23), run with `wibo`, pinned by `tools/probe/pin_check.sh`. The
  `.comment` string doesn't identify the build. The build runs patched copies that `make` writes from it (`tools/src/mwpatch.c`): they
  restore two pieces of state the original compiler had by accident, from `config/uninit/` and `config/helper-regs.tsv` (below, Rulings).
- **Flags:** `-c -g -lang c++ -Cpp_exceptions off -RTTI off -str readonly -gccinc` (`-lang c` for `mwUtils_PS2.c`) plus the unit's row of
  `config/flags.tsv`, which records its evidence:
  - `source/` units `-O2,p` (`water`: `-O3,p`); `system/` units `-O4,p` for the core library, `-O2,p` for the I/O-style ones;
  - `-inline auto` where a function exists out of line *and* inlined in its unit; `level=N` where retail expands a deeper chain.
  - A wrong set looks like a wall: `flags UNIT` compares the sets, `flags -w` writes the row.
- **Compile-unit groups:** `system.cpp`, `libcc3d.cpp`, `libccs.cpp` (in `system/`) and `gamectrl.cpp` include other `.cpp` files, as the original did
  (`config/groups.tsv`). An included file has no object and no flags row, but every tool takes its path. Types, statics and helpers are
  shared in a group; a lane that owns one file of it owns them all.
- **The engine headers are precompiled** at `-O2,p` (`include/system/engine.pch`). An inline body in one is written plainly, in its class; a
  pragma there is wrong.
- **Downloaded, never committed:** `compilers/`, `tools/bin/`, `tools/binutils/`, `tools/permuter/`, `tools/ghidra/`.

What the compiler does with a spelling is in `docs/compiler-notes.md`. The ones needed most:

- **A local recorded in `v0`, while the code keeps it elsewhere, was set straight from an inline call,** a `?:` or a kept expression; one with
  a real register was not. This proves or rejects an accessor even when the word count doesn't move. Restore all missing accessors before judging: they hide each other.
- **The original declares its locals in the reverse of the debug info's listing.** Set the order and the blocks first, then judge accessors.
- **An argument loaded early marks a missing inline helper.** Never keep the temporary the permuter makes of it.
- **Retail's line numbers show its statements:** several lines for one of ours mean several statements, one line for several of ours mostly an inline helper.
- **Tags are cleared with the C store** (`*(u_long128 *)tag = 0`), **vectors with `ccVu0ZeroVector( v )`.** Its asm is `volatile` and changes what is worked out again.
- **An operation retail performs belongs in the source,** even one that changes nothing. A cast or a mask without an instruction of its own is a steering device.

## Project adapter

Run everything from the repository root. Bash scripts are in `tools/scripts/`, the C programs behind them in `tools/build/` (from `tools/src/`,
built by `make tools`): `rules`, `dwarf1`, `dump`, `lit`, `globals`, `fcheck`, `xcheck`, `vptr` and `stall` are called there. UNIT is a path like
`source/area01.cpp`, SYMBOL a mangled name. Prefer these to a script of your own.

**Judging**

| verb | command |
|---|---|
| `build` | `make -j12` (`make EXTRA=...`: trial flags, rebuilds everything) |
| `match` | `match [-n] [-v] [-s SYMBOL] UNIT`: compile one unit and compare it. `-n`: with the parked bodies, built apart from the default objects |
| `diff` | `diff [-n] [-r \| -p] [-a \| -c N] UNIT SYMBOL`: retail left, ours right. `-r` ignores register names, so what is left is structure: look at it first |
| `report` | `report [-d]`: both progress numbers; `-d`: what changed since the last run, for a header change |
| `rules` | `tools/build/rules FILE...`: [match] findings and advisories |
| `census` | `census [-p \| -o \| -g mutation] [UNIT...]`: locals against retail's debug info. An invented one makes the function `MATCH-PENDING`; `-o`: order and blocks; `-g mutation`: its matches against Infection's record and Vol. 3's |
| headers | `headertest` (they compile; sizes, layouts, mangled names), `tools/build/vptr HEADER...` (vtable pointers): after every header change |
| `gate` | `gate`: clean rebuild, images hashed. Needs a committed tree |
| `check` | `check`: all of the above and `xcheck` (a second judge that shares no code with `fcheck`) in one summary. Needs a committed tree |

**Evidence**

| verb | command |
|---|---|
| `disasm` | `disasm [-c] SYMBOL [OVERLAY \| UNIT]`: retail's code with referents and literals (`-c`: compact); `-a ADDR [SIZE]`: by address. `DISC=mutation` (or another game, `jp1` to `jp3`) before it reads that disc; so does `xref` |
| debug info | `tools/build/dwarf1 func\|type\|var iso/SLUS_202.67 NAME`: signature and locals; a layout (`--all`: every unit's); a global's type, address and units |
| data | `tools/build/dump iso/SLUS_202.67 NAME` (or `-a ADDR TYPE [COUNT]`): a global as a C initializer; `tools/build/lit` for an `@N` literal. `dump ELF -g GAME NAME` or `-g GAME -a ADDR TYPE [COUNT]`: out of another game's files (types from ELF; `any`: text or a word) |
| `xref` | `xref SYMBOL [UNIT]`: every retail function that refers to it |
| `lines` | `lines UNIT [SYMBOL]`: the original's statements beside ours. `J` several of ours on one retail line, `S` one of ours over several, `O` order, `-` one side only. `-m`: matched functions, `-s`: parked ones |
| `nestifs` | `nestifs [-w \| -c] [UNIT...]`: conditions of matched functions that were two nested `if`s |
| `locals` | `locals UNIT SYMBOL`: each local's register or slot, retail beside ours. `-m`, `-v`: functions with an accessor too few or too many; `-o`: declaration order |
| `regs` | `regs UNIT SYMBOL [NAME=REG...]`: why the registers differ, and which local has to move |
| `sister` | `sister [-d] jp1\|jp2\|jp3 SYMBOL`: the same function on a Japanese disc. `-c UNIT SYMBOL`: our source by the older compiler; `-m`: matched functions it disagrees with |
| `port` | `port GAME [UNIT...]`: another game built from our source, a unit's open functions with their words unpaired, and the data that differs; `port all`: the three games in short, with what was gained and lost since the lane began (`port -b all` sets that baseline); `port -s SYMBOL GAME`: one function; `port -d [-r] [-a \| -c N] SYMBOL GAME`: its code beside ours, as `diff` shows it (a round of the stall limit) |
| `clones` | `clones [-m MIN%] [UNIT...]`: unmatched functions that nearly repeat another one |
| `helpers` | `helpers WORD...`: the inline helpers that exist (search before inventing one); `-d`: the same body in several files |
| `decompile` | `decompile SYMBOL...`, `decompile -u`: Ghidra's draft, never source (Repository hygiene) |
| class | the class's header in `include/`; its vtable: the `R_MIPS_32` relocations of `__vt__<n><Class>`, in slot order |

**Changing source**

| verb | command |
|---|---|
| `variants` | `variants [-g GAME] [-j] [-w NAME] UNIT SYMBOL [SPEC]`: up to 24 spellings side by side, `src/` untouched but for `-w`. SPEC is written by hand in the command: `@@ NAME` lines, each followed by `OLD ==> NEW` or a `<<<<`/`====`/`>>>>` block (all forms: `tools/src/variants.c`). `-d`: the orders of its declarations; `-j`: Vol. 2's verdict too; `-g GAME`: against another game, naming what the spelling would break in Infection |
| `probe` | `probe [-b] [-l] [-j] UNIT FILE [SPEC]`: what the compiler does with a small test file, kept outside `src/` |
| `flags` | `flags UNIT [FLAGS...]`; `flags -w UNIT "FLAGS" "EVIDENCE"` |
| `uninit` | `uninit [-g GAME] [-l \| -w \| -t] UNIT SYMBOL [SET]`: is the float-load order only the uninitialized byte? `-w` writes the row, `-t` a trial one (take it out before parking) |
| `helperregs` | `helperregs [-g GAME] [-s \| UNIT... \| -d UNIT SYMBOL]`: what the helpers' register record changes |
| `permute` | `permute [-g GAME] UNIT SYMBOL`, then `permuter build/permute/SYMBOL -j8 --better-only` (another game's folder is `SYMBOL+GAME`). Score 0 is a candidate, not a match. `overnight [-g GAME]`: every open register wall of Infection and Mutation, or of the game named, unattended; `overnight -r`: its results |
| `declorders` | `declorders -m [UNIT...]`: the original's declaration order in matched functions, wherever they stay exact |
| units | `scaffold UNIT` starts one; `put`, `park`, `unpark [-a]` move bodies and notes in and out of `NON_MATCHING`; `walls [-w]` lists the parked ones |

**Running the project:** `lane start|merge|push` (Lanes), `progress` (the README's image and figures, after `check` passes on `main`), `declare-globals`
(missing externs). `config/functions.tsv` is generated: `tools/build/dwarf1 units iso/SLUS_202.67 > build/units.tsv`, then `tools/build/functable
iso/SLUS_202.67 build/units.tsv config/original-asm.tsv config/no-debug.tsv`.

### What fcheck checks

Every unrelocated word equals retail's; every relocated word has a relocation of the same type in the same place, equal bits outside the field and the
same referent (a named target by name and addend, an anonymous `@N` literal by its bytes, a function's static by name up to its `$N`). Sizes agree.

- A word against a linker-defined symbol is rebuilt from that symbol's retail value; a VU1 microprogram label takes its addend from retail's pair.
- A merged inline copy (unit `?`) is judged where retail kept it. A copy retail's linker dropped is `SKIP`ped.

## The byte gate

**Ruling: code + data.** The gate rebuilds the loaded images (the ELF's `main` segment and each whole `.PRG`) from the compiled objects and hashes them
against `config/gate.sha1`, with retail bytes where no source exists. Every function in the default build must match, so unfinished work
stays parked. Debug sections are evidence, not gated: layout changes are free.

Blind spots: `fcheck` rebuilds the image, not the original linker, so link order and section placement aren't proven; data is compared object by
object (`fcheck -d`: bytes, pointers, whole literals by their recorded size, globals defined twice), not placed.

`banked` means the gate printed `GATE OK`. Report only from that line.

## Code rules

The catalogue is `decomp-code-rules` (`references/rules.md`). Two laws always apply:

1. **The bytes win.** When a style rule and the bytes disagree, keep the bytes and write `// RULE-EXCEPTION: <rule>, <reason the bytes give>` at the
   code; the function counts. A plain spelling the bytes need is no exception: a comment saying why is enough.
2. **Identical bytes alone are not a match.** A function counts only when it also passes every [match] rule: R1 (one type, one declaration), R2
   (one `extern` per global, in its header), R4 (no fixed-offset casts), R13 (real vtables), R17 (no fake code: probes, dummy locals, `volatile`
   carriers, dead stores, steering casts or blocks), R18 (assembly, as ruled). A byte-exact body that fails one stays parked with
   `MATCH-PENDING: <rule, reason>`: kept, listed, not counted. Naming (R7) is not required.

Progress is two numbers, from `report`: **matched under the rules** (the headline) and **bytes matched**.

### Code-rules profile

| item | this project |
|---|---|
| dialect (R22) | Metrowerks C++ (2002): no `nullptr`, `auto`, `enum class`; `long` is **8 bytes** (EE), `u_long128` 16; enums 4; `bool` 1 |
| naming (R7, R8) | original names from symbols and debug info, verbatim; invented ones only where nothing is recorded, marked as invented. `pad`/`pad0` members the debug info names are original |
| layout (R23, R32, R33) | **Ruling: id Tech 4 C++:** Allman braces, 4-space indent, spaces inside non-empty parentheses (`Foo( a, b )`, `Foo()`), the pointer on the name (`ccChar *ch`), the `/* ==== Name ==== */` banner `scaffold` writes, 79-column soft limit and none over 120. C functions without parameters are `( void )` |
| placeholders (R7) | `FUN_`, `DAT_`, `sub_`, `unk_`, `local_`, `param_`, `field_0x`, `var\d+`, `iVar\d+`, `uStack` |
| parking | `#ifdef NON_MATCHING // ADDR SYMBOL OPEN: N of M words, <class>: <what differs>` around the whole function: measured, no history. An empty scaffold body needs no note |

### Rulings

The full text, evidence and how to revoke each: `docs/rulings.md`. **Only the user relaxes a [match] rule or adds a function to a provisional
ruling;** such a function carries the ruling's name in a `// RULE-EXCEPTION:` marker, and `report` counts them.

| ruling | what counts |
|---|---|
| R18 ruling | assembly is not source, except (1) an original asm helper: a macro in a header, one operation each, its retail evidence in a `RULE-EXCEPTION: R18` comment above it; (2) a function that was assembly in the original, counted neither way. Never assembly in a `.cpp`, or to steer code |
| UNINIT-TABLE ruling | a function that differs only in the float-load order the compiler's uninitialized byte decides, once `uninit -w` has written its set |
| HELPER-REGS ruling | a function that differs only by the runtime helpers' register record, once its unit has a row in `config/helper-regs.tsv` (the orchestrator's) |
| UNIT-DECLARATION ruling | a `.cpp` that declares a global itself, where the debug info records another declaration for that unit and the bytes need it |
| LOCAL-ALIGNMENT ruling | an `aligned` attribute below 16 on a local array whose frame slot shows it |
| PROVISIONAL-VOLATILE ruling | five functions with a `volatile short` for a 16-bit angle |
| PROVISIONAL-STATEMENT ruling | fourteen functions with one guessed statement, where retail proves that one stood there but not which |
| PROVISIONAL-CAST ruling | seven functions with a cast to the type a value already has |
| PROVISIONAL-NOINLINE ruling | `ccDLSortNode::StoreDLNode`'s `#pragma dont_inline` |
| PROVISIONAL-GOTO ruling | `Func_str9000`'s `goto` in the `BossSkillName` constructor |

The provisional ones are to be replaced by the original source: try each new lead on them.

## Headers and data

One header per module, `include/<dir>/<unit>.h`, maintained by hand (`headergen` made the first version; running it again would overwrite them), plus `include/sdk/sce.h`.

- **What the debug info can't tell:** class or struct (plain data is `struct`, the rest `class`, all public); `const` and unused parameters (the
  mangled names have them; a C function's are lost); the vtable pointer's place (declare the first virtual where retail's constructor stores the
  vtable, which `vptr` checks).
- **VU types:** a `float[4]` whose offset needs 16-byte alignment is `sceVu0FVECTOR`; one aligned by luck stays `float[4]` without other evidence.
- **Unknown ranges** keep `unk_<offset>` (R27). **Unit-private types** (one name, several layouts: `S`, `packet_*`) are defined in their unit (R1).
- **Inline members:** a constructor, destructor or small virtual that retail keeps as a merged copy is written in its class. What the
  compiler makes itself (a nested type's, a derived class's empty virtual destructor) isn't declared. One helper has one definition, in its type's header.
- **After a header change:** `make`, `report -d`, `headertest`, and `port` for the other games.
- **Data:** a global gets its definition in the unit that owns it (`globals` infers it from the layout), with retail's name and type.
  Compiler-made data (string pools, `@N`, switch tables, `__sinit_`) has no name in source.

## Workflow

1. Pick a unit; `scaffold` it if it has no source yet.
2. For each function, in binary order, read `disasm`, its relatives (`clones`), `dwarf1 func`, and its callers and callees. **The local census is
   complete:** MW records every local of every scope, so one the source adds is invented. It records none for an inlined helper's locals and
   parameters, a local never used, or a small array kept in registers: a value with no local usually lives in an inline helper. When a recorded
   local's use left no trace, give it a neutral initializer and the comment `// the debug info records it; nothing reads it`; a specific guessed
   value is invention.
3. Write the body inside its `NON_MATCHING` block; iterate with `match -n` and `diff -n`.
4. On `MATCH`: `unpark`, drop the scaffold's register notes, commit, `rules`, then finish the source (`matcher`).
5. When it stops improving, fix the earliest class that differs: call set, control flow, size/frame, then register/schedule. Look for a
   missing helper before anything else; `permute` only the last class.
6. Stop when the rest is bounded by evidence: park it with its measured note. A wall is a written body whose last difference no source spelling has
   explained yet; an empty body is unwritten work.

### Which tool, when

| at this point | run |
|---|---|
| starting a unit | `clones UNIT`; `census -p UNIT` if it has parked bodies; `flags UNIT` once the first bodies compile |
| before writing any inline helper | `helpers WORD...`; `lines` says whether the original called one there |
| a body differs | `diff -n -r`, then `lines`, then `locals`; the word table last. Then the sign in `docs/compiler-notes.md` |
| any open function, before trying spellings | `sister jp2`, `jp1` and `jp3`: is it the same there, or an earlier wording? |
| another game's function or table that nothing names | `DISC=mutation disasm -a ADDR`, `dump -g mutation`, never a reader of your own |
| two or more spellings to try | one `variants` batch (`-j`), never edit-and-`match` in a loop |
| what the compiler does with a construct | `probe` |
| only registers differ | `locals -o`, `regs`, `lines` until no row is unexplained, `variants -d`, then `permute` |
| only float constants load in another order | `uninit UNIT SYMBOL` |
| `a2` where ours has `a0`, near a float-to-int conversion | `helperregs UNIT` |
| a park note | `put UNIT` with an `@@ SYMBOL NOTE` line and no body, never `sed` |
| the unit is done | `unpark -a UNIT`, `rules`, `walls -w UNIT` |
| a matched function, for the original's wording | `declorders -m`, `lines -m`, `nestifs`, `locals -m`, `sister -m`, `census -o`: a change is better when it stays exact, clears a row and brings Vol. 2 (`variants -j`) no further away |

### The stall limit

`diff`, `match`, `variants`, `regs` and `port -d` enforce it (another game's function is tracked as `SYMBOL+GAME`); `tools/build/stall list` shows the state (`build/stall.tsv`, per checkout).

- **A round** is one change of the function's compiled code, or one `variants` batch. **The count** is the words left unpaired when both sides are
  lined up by content, so it can fall while `N of M words` stands still.
- **Six rounds in a row without a lower count** (`lane start --stall N`) stall the function: the tools then show only its best count. Park it with its
  note and move on; a lower count reopens it.
- **A new lead** reopens it once: `tools/build/stall lead SYMBOL "<the lead>"`. It comes from outside the function's own trial and error (a helper seen
  elsewhere, a type fact, unused debug info); another spelling never is one. More leads go into the report: only the orchestrator runs `stall reopen`.
- **There is no way round it.** Trying variants of a stalled function by any other route breaks the limit; header and helper trials go through `variants` too.
- **A verdict is a lead, not a fact.** "Ruled out" holds for the source and the test it was made with, which the note names; when either has
  changed, it may be tried again.
- **Searches are short in a lane:** `permuter` and `uninit` stop after 200 seconds on a `lane-*` branch, because a worker's prompt cache lasts 5 minutes. Never
  end a turn or `sleep` to wait for a long job: work on another function.

## Lanes

Lanes run in git worktrees, `Decomp-slots/slot{1,2,3}` next to the main checkout, parked at `main` between lanes; on Sonnet, or on Opus where the user
asks for it (no Haiku). **A lane starts only on the user's go-ahead.** `lane start` makes the branch, the function list and the leads (`build/lane-*.txt`; `--game GAME` for another game's);
`lane merge` rebases, reruns every check, refuses a lost match (here or in another game) and fast-forwards `main`.

- **Ownership:** a lane owns its units' source, module headers, `config/uninit/` tables and rows of `config/flags.tsv` (through `flags -w`). A header that other
  units include belongs to the orchestrator unless the prompt gives it to the lane; so do `tools/`, `config/` and the Makefile. The worker reports a change it needs there.
- **Findings file:** `notes/lanes/NAME.md`, made by `lane start`. Each conclusion goes in before the next function starts, committed with the
  work: the function, the evidence, what was ruled out and by which test, what was not checked. A replacement worker reads it first. After the
  merge the orchestrator moves what stays useful into park notes, `docs/compiler-notes.md` or this file; `main` keeps no lane log.
- **Passes** are the orchestrator skill's: plain matching, helper recovery, structural, finishing (in its own commit). Stop when no structural lead is open.
- **The prompt** holds the slot and branch, "read `AGENTS.md` first", the skill, the goal and function list, what others own, the findings file and the working
  rules. **The report** is the two numbers, one line per open function, and what was not checked.
- A cause that can occur elsewhere is searched for in the whole project after the merge.

## Repository hygiene

- Never committed: `iso/`, `build/`, `tools/build/` and the downloaded toolchains. Worktrees hold symlinks to them, so stage files **by name**, never
  `git add .` or `-A tools`: a merged symlink deletes the real directory. The repository is public: no local paths or user names.
- Commit messages name the change: `match: ccLayer::Del`, `tools: ...`, `include: ...`.
- Source comments explain the code: markers, codegen constraints, banners, why a block exists, the original's quirks. No history, scores or dates.
- Generated output goes in `build/`, tool inputs in `config/`. A new tool is written in C, or in bash where it only joins existing ones; no Python. Its header
  comment is its manual (`-h`): keep it current instead of describing the tool here.
- A check that tested nothing has failed: read its count, not only its verdict.
- Matching work runs no test suites: comparing with retail is the verification. Tooling changes run that tool's checks (`pin_check.sh`, `headertest`, the gate).
- A decompiler gives a first draft only: names, types and locals come from the debug info, and none of its placeholders or casts survive.
- An emulator is a last resort, for what the static evidence can't settle.
- Only `main` is pushed, with `lane push`, whenever `check` passes on it. Anything else is the user's call.

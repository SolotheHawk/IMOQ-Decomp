# lane shape-30: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## SendMessage: exact, still MATCH-PENDING (R17); the added line is located, its wording isn't
- Vol. 1 loads the sender inside `if ( !GetEntryAI( m->sender ) )`: its source has no local. The American version and Vol. 3
  load it on the line of `int result = 0;` (9809; Vol. 3 11022), after `result`'s own store, with 7 more lines before the
  test of the time (3 in Vol. 1). So 4 lines were added there, together with the member `state`.
- What is exact (`variants`): the id in a local used by the call; a local set and never read (`int s = m->sender;`, the call
  reading `m->sender` itself); a dropped inline call that keeps its parameter in a local. The first two leave a record
  retail lacks (census). An inline call that returns 0 into `result` loads before `result`'s store (1 word pair swapped).
- Lines (probe, about 40 statements, compiled as personal.cpp is): a load always gets the line of the statement it was written in, inline
  calls from headers, nested ones, dead branches, loops and switches included. So the original had it on the line of
  `result`, not on one of the free lines after it.
- Records (probe): int, unsigned, short, long and reference locals are always recorded, read or not. A member of a one- or
  two-member struct or union, or an element of a small array, is not. Nothing shows that there was one: not adopted.
- Not checked: the permuter; a class with a constructor on that line.

## StoreDLNode (and AddPacketBack with it): exact with a pragma; the pragma is the only explanation left. Needs a ruling
- Read in the compiler: a function becomes an auto-inline candidate at 0x466157 if auto_inline is on, dont_inline is off, 0x464f10 accepts its
  type (refuses varargs, and a class passed or returned by value that needs a constructor or destructor) and 0x4660c0 its size (at most
  15 statements, at most 1 KB of locals). StoreDLNode takes one pointer, returns nothing, has no local and a 48-byte frame.
  It has about 6 statements; ten more would have to stand on the 5 or 6 free lines of 1184-1200, without a trace.
- The caller side has no check for recursion: a probe with the same body expands into 127 self-calls under level=6, in ccDLSort's shape, as a
  free function and with a return value. The 2.4 compiler does the same.
- Every disc agrees: Vol. 1 and Vol. 3 have the same 24 words and line spacing, and `AddAll`, defined later, calls it on all three
  although it is small and defined earlier. So the function itself was no candidate, in both builds.
- How far such a pragma reached (trial, whole group built each time): `auto_inline off` around StoreDLNode only is exact for all 145
  functions. Up to the end of the file, or for all of syslayer.cpp, it loses ccRefrashDL and InitCCSys, which expand a later function
  of this file. `dont_inline` over the file loses 19. So it ended before `ccLayer::Refresh` (line 1331).
- AddPacketBack is called, not expanded, only because it is defined after StoreDLNode; that needs no pragma.
- Which pragma it was (`dont_inline` or `auto_inline off`) can't be told: both are exact.

## Data_Control::Init: MATCH, unparked: `m_StratProc = n = 1;`
- The stand-in was `n = 1; m_StratProc = n; m_Max = n;`. That the loop counter n holds the 1 is real, though: `regs` shows that of the variables
  alive there only n (145 neighbours) and `this` have 25 or more, so only n is given its register ahead of the two saveSys loads. With the
  1 in any variable of its own it gets v1 and the loads v0 (9 words): bool, typed constant, enum, setters, several-return inline.
- Retail has the 1 and its store on one line (948), with the line before it (947) taken by m_PrevFlg: no line for a separate `n = 1;`.
- Vol. 1 decides: compiled by the older compiler, `m_StratProc = n = 1;` gives the disc's code there (111 words left in the
  function, all from members and calls that differ), while `n = 1;` before it, on the same line or by a comma, leaves 9 more. Reversed
  (`n = m_StratProc = 1`) and `m_Max = n = 1` aren't exact in ours. `m_Max = n` can't be told from `m_Max = 1`; the plain one is used.
- Not checked: other functions with a constant in a loop counter's register (a cause that can occur elsewhere).

## initEntryCCS, and cname in ccThDrainEnemy: the alignment of 8 was written in the source. Needs a ruling
Read in the compiler, then checked by building:
- 0x434960 gives stack locals their places: one pass for each alignment, 1, 2, 4, 8, 16, ..., each going through the locals and filling the
  frame from its top down. That is why the 16-aligned buffers of the inlined helpers lie below the caller's three names.
- 0x459000 gives a local's alignment: its own alignment bits if it has any; else, for 16 bytes or more, at least 16. The flag for that
  (0x57db5f) is set by the processor, R5900, at 0x436cfc, and nothing clears it. So a char[30] gets 8 only from its own bits.
- Those bits come from an `aligned` attribute (0x430c40), on the declaration or in a typedef of the array (probe: same code). The
  other setter, `#pragma align(8)` (0x4381b5), moves globals only: tried around both functions and over the whole unit, no change.
- Values (variants): only 8 is exact; 4 leaves 10 words, 1 and 2 leave 12, 16 or none 31. Both ccsName need it.
- Second witness: Vol. 1 (older compiler) and Vol. 3 have all three names at the same offsets (232, 272; 272). Built by the older
  compiler our body is 11 words from Vol. 1 with 8, 41 without, 21 with 4.
- Not known: whether the attribute stood at each name or in a typedef for a file name. The debug info keeps neither.

## ccThDrainEnemy: the `( (ccTscb *)data )->` casts are gone; only cname's alignment is left
- `tsm = (ccTscb *)data;` belongs after `wk->eflag = 0;`, not first: exact with plain `tsm->` everywhere. Retail has free lines there (4372 to
  4375) and none between `wk = new` (4370) and `wk->eflag = 0;` (4371); set first it is 93 words off.
- Why: retail records tsm in v0, so it is merged into the parameter `data` (number 32 for the register allocator, not 122). The compiler replaces
  tsm by data only when the copy is the function's first statement; any later use of data undid that, which is all the casts did.
- Can occur elsewhere: a local copied from a parameter, recorded in v0, with s0 and its neighbours rotated: try the copy further down.

## MakeHill and DrawMiniMap: an asm in a branch that is never taken really stood there; no helper is needed. Needs a ruling
- Both are exact from plain expressions (`x / 2 * 2`, `subx * 2`) and code-less statements written `ccASSERT( 1 )`: one in MakeHill, three in
  DrawMiniMap. The invented helpers SetHillHeight and MapDots, with their made-up `unit` parameter, are gone.
- Read in the compiler: an expression is shared only where it is available on every way in (0x4c54c0). The pass that removes unreachable blocks
  (0x4c1130) keeps one only if its byte +0x43 is set, which only an asm statement does (0x4c1050 to 0x4c109b). What such a block rejoins loses
  every shared expression. Probe: a dead return, call, store to 0, endless loop, goto, constant switch or loop all leave the sums shared; ccASSERT doesn't.
- With the sharing pass switched off by a pragma (diagnosis only), plain source is 3 words from MakeHill, so nothing else is missing.
- Place: in MakeHill one anywhere in the loop, or before it, is exact. Lines 2079 (American) and 2063 (Vol. 1), between SetHeight and
  the mnt store, hold no code. In DrawMiniMap there is a free line before the first call and after the first and the second, on both discs.
- Ruled out (variants): helpers that step their own parameter (12 to 36 words left; `regs`: they merge x and y, while retail records
  x, y, i and j as variables of their own); x and y through pointers or references, null-tested ones included; an assertion on a constant
  argument in the sprite helpers (dropped at once, or it ends the sharing only at its own place); CheckHill's cells written out or in a struct.
- Not known: what was asserted. ccASSERT is the only macro known here with an asm in a branch; a debug macro switched off for release would
  look the same.
- Open on Vol. 1: the older compiler leaves our `cell[2]` on the stack, the disc has it in s7 and s8. A struct is 8 words off on the American disc.
- Can occur elsewhere: a function that works sums out again after a call while its locals keep retail's registers: try `ccASSERT( 1 )` as a
  test for such a statement.

## Func_str9000: the `goto` in BossSkillName's constructor looks like the original's. Needs a ruling (R14 or R17)
- Retail: `bnez game`, then the block that clears layer and mask, then two `beq` back into it for status 2 and 7. Vol. 3 has the same code;
  Vol. 1 has no BossSkillName at all, so it says nothing.
- Exact: every form with a label in that block and a jump to it (if/else as now, early returns, a switch with `case 7: case 2: goto none;`).
- Not exact (variants, words unpaired): one `||` condition in any grouping 6; its negation, or a goto to the end, 5; the block written twice, directly
  or by a clearing helper, 5, three times 10; switch 6; `while` or `for` 4 (two words longer); the test in an inline function, seven forms, 9 to 14.
- Equal blocks stayed separate in every form that has them, and the compiler's list of passes names none that merges them. That none exists
  was not read in its code.
- The project has matched functions with a goto to a shared block (`cancel` in stream.cpp, `sword` in spc.cpp), but those jump forward.

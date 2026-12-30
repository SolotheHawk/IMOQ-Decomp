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

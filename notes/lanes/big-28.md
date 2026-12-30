# lane big-28: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccEvent::Execute: MATCH (was 305 unpaired, the frame only)
- **Compiler fact (probes on a cut-down Execute with cases 6, 8, 9, 137 and 144, read by stack slot):** a spilled value that is handed
  to an inline helper's parameter gets a 16-byte, 16-aligned slot; an ordinary spilled local, and the first element of a promoted
  local array, get 4 bytes. Slots are given from the top of the frame down. So "unused words" between slots are alignment, not hidden
  locals, and a slot's size tells whether its value went through a helper.
- Retail's slots read that way: in cases 8 and 9 alike the first line has 4 bytes and the second 16. So both cases call an inline
  helper (case 8 through `ccEvChangeInfo`, new, invented name; case 9 through the existing `ChangeInfoHidden`), and the lines are a local
  array used from element 0: `char *str[3]`, not the members 1 to 3 of a `ccMsgData`. Either change alone gives other slots.
- Uninit set 19,21,23,25,165,...,222 (24 constants) is now a row of config/uninit/source/evmng.tsv.
- Ruled out by slot, not count: the array's length (3 to 8: no effect); a line getter like useitem.cpp's ccGetMsgLine (all four lines
  get 16 bytes); a helper that takes the array (all 4 bytes in case 8).

## ccEvent::CamCtrl: MATCH (was 5 unpaired)
- The type test reads through a helper with a const reference: `ccGetCharType( const ccChar &ch )` (invented name), used in GetEnemy and
  GetNpc, both still exact. **Compiler fact (probe):** two loads of one member, one through a const-qualified access and one through a
  plain one, aren't shared by the block-level pass that is left in a function with a `volatile` asm. With a const *pointer* (a const member
  function too) an ordinary function doesn't share them either; with a const *reference* it does. Retail's GetEnemy shares them, its
  copy expanded in CamCtrl doesn't: of about 80 forms probed only the const reference gives both.
- So a repeated load in a function with a volatile asm need not mean a branch (events-27's reading): a const access is a second cause.
- Not decided by the bytes: whether the type, the id or the base pointer is what the helper returns (each is exact in both functions).
  A helper that does the test itself (`type & mask`) is ruled out by GetNpc, which it breaks.


## How the compiler gives out registers (read from mwccps2.exe with Ghidra, confirmed under gdb)
- Graph colouring: 0x4a72e0 builds the graph and merges copies, 0x4aed10 orders the nodes, 0x4af040 colours them, 0x50a5e0 works out costs
  (2 per use, 1 per definition, times the block's loop weight). Node: 30 bytes at *0x57c778: +4 object, +0xc cost, +0x10 number, +0x12
  register, +0x16 remaining neighbours, +0x18 all neighbours. Object: +8 name, +0x28 -> +0x30 its number. Instruction: +0x18 source line.
- Order: pass over the nodes by ascending number, take out each that has fewer than K neighbours left (25 for integers), repeat; if none can go,
  take the one with the lowest cost / neighbours. The last one taken out is coloured first and gets the lowest free register (s0 first).
  So among variables taken out in one pass the HIGHER number gets the lower register, and cost plays no part there.
- Numbers: 32 is the first parameter (`this`); then the block's repeated expressions and the inlines' temporaries (the later in the source,
  the lower); then the results of inlines with several returns; then the other temporaries; then the named locals.
- A local set from an inline's result (or a `?:`) takes over that temporary's number, the lowest of all it is set from. That is the
  local retail's debug info records in v0. A single return (or `?:`) gives a number in the 200s here, an inline with a return per
  branch one in the 300s, a local without any such call its own, in the 600s.
- Temporaries of accessors have lower numbers than a named local, so they are taken out before its turn: reading members through
  accessors can move a named local from an early register to a late one without changing one instruction.

## ccMenuCtrl::Disp: MATCH (was 859 of 5408)
- Retail's registers need the numbers cmnd < n1 < i < n0 < ml. Then `this` still has 25 neighbours in the last pass (n1, i, n0, ml, cmnd), is
  taken out last and gets s0. The two clues of the task were one problem.
- (1) the enemy gauge is in n0, `cmnd->GetHP() * 50 / cmnd->GetMaxHP()` (existing accessors; raw members: 3 unpaired);
  (2) `i` from an inline with two returns, `ccIsOn( still )` (invented name); `still ? 1 : 0` leaves 898 unpaired;
  (3) `n0 = cmndt->base->type`, not GetType() (253 unpaired). Then uninit set 18 for the late 39.0f. No local added; census clean.
- Not explained: retail records n0 in v0, ours in s2. So some n0 is set from an inline with several returns, before the last `still`
  line. `game->inBattleCnt` (one retail line with its test) is a candidate; not tried. The bytes don't need it.
- The lead "a second inline level ranks lower" was tried on n1's gauges: a second level around ccGetBarWidth didn't change the order.

## ccMenuCtrl::GateMenu: MATCH (the invented local n is gone)
- y had 34 neighbours, stayed for the second pass and was coloured before the loops' temporaries. With `game->GetServer()`,
  `game->GetTown()` (both exist, mother.h) and `ccGetTownMove( saveData, i )` (invented name, menu.cpp) it goes in the first pass, with
  retail's one y for the three counts. All three are needed (any two: 51 unpaired). The earlier "one count must be another object" was wrong.
- The other three tests of townMoveFlag in menu.cpp use the helper too and still match. Its place is ccSaveData, beside SetTownMove
  (sdmng.h): `int GetTownMove( int n )` matches as well.

## eventSub, ccEventFlagSet: not touched
- The candidates for the missing statement give the same code, so the allocator says nothing about them either. No new evidence.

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

## ccMenuCtrl::GateMenu: exact, still MATCH-PENDING (one local too many)
- **Compiler fact (probe on the whole function):** what raises y above the loops' temporaries is the expression `y + 1` standing three
  times. Any two are enough for retail's registers if the third count is another object, or if one of them isn't `y + 1` (`+= 2`, `--`).
  All spellings that fold to `y + 1` count alike: `+= 1`, `+= true`, `+= 1u`, `-= -1`, an enum, a const, a helper returning n + 1 or
  stepping its parameter, `continue`, `else`, `?:`, `&&`, do/while, a volatile asm or ccASSERT( 1 ) before the loops.
- So retail had one of the three counts in something the debug info doesn't record. That fits an element of a small local array or a
  member of a small struct (both exact here, both promoted and unrecorded), but nothing says which count or what type: a guess, not written.
- A further use of y (`CheckOperate( y = 16, 0 )`) also lowers it, but moves the load of eventMng: 1 unpaired.
- Ruled out: the declaration order (the four orders tried are the same), the button in y, index and count swapped in one loop.

# lane walls-30: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Mechanism 1: a test that leaves no code still keeps its variable alive for the register allocator
- `if ( x ) { y = 0; }` with the store unread: the store goes before the registers are given out, the branch only after. So x's life reaches to that
  test, with every temporary on the way as a neighbour, and nothing shows in the code. An `if ( x ) {}`, a read, `x = x` or a store without the test
  go in the front end and change nothing.
- Seen: `variants` on SimplePlayStream (7 to 0) and `regs -n`; that the branch goes after the allocation is inferred from both.
- Sign: `regs` asks for one local with N more neighbours, and N is the number of temporaries in the code after its last visible use.

## SimplePlayStream: exact, MATCH-PENDING (R17) (was 7 of 82)
- regs asked for ccs with two neighbours more. The last loop has exactly two temporaries (the parameter's load and the -1), so ccs lives through that loop.
  `while ( ccs )` for it confirms this: all registers right, only the loop's own test differs (2 unpaired).
- Exact: a test of ccs, either way round, around a dead store to ccs, tsmStrm or num, before or after ccDeleteThread, or in the loop behind the breath;
  the same in an inline helper. Longer: in the loop's `== -1` arm; a test of ccs->state leaves its lhu and andi.
- So the test is proven, its wording isn't: a PROVISIONAL-STATEMENT case, for the user. Free retail lines: 705 to 709 (between the loop and
  ccDeleteThread) and 711, 712 (behind it). The sister ccEventStream has `if ( sm ) { ... }` behind its ccDeleteThread.

## ccDeleteCmnd: MATCH with a one-line change of common.h (was 33 of 111)
- `regs -a`: retail has cmndt served before the temporaries of `cmnd->cmndLink` and of the test behind the relink. A code generator's temporary
  always has a higher number than a named local, so in retail those two are front-end temporaries. An inline helper that keeps the value in
  a variable of its own makes them so; one that only returns the member doesn't (the return is substituted: ccNextCmnd as it was, one or two levels deep: 33).
- cmndt's own record (v1) needs `if ( ( cmndt = cmndPcRoot ) == cmnd )` (retail's single line 1295) and the plain `cmndt = cmndt->cmndLink`: both together.
- Needed in common.h (orchestrator): ccNextCmnd's body `ch = ch->cmndLink; return ch;`. Then in gamectrl.cpp's ccCheckInAreaCmnd
  `for ( cmnd = cmndPcRoot->cmndLink; ...` (without the helper: its only use there goes), and `unpark source/gamectrl.cpp ccDeleteCmnd__FP6ccChar`.
  Tested together: 1 gained, 0 lost in the whole project, census and locals clean.
- The other form, `ccChar *next = ch->cmndLink; return next;`, loses ccSkillDamage, both ccSkillModifyCondition and CheckBossEntry.
- Not checked: whether other getters of the headers want the same form.

## FIELD::SetSmallMESH: MATCH with the unit's right inline level and a helper-regs row (was 40 of 439)
- field.cpp was built with `-inline auto,level=2`. With level=3 (4, 5, 6 and 8 too) the plain body that was parked is exact, with the row
  `source/field.cpp	SetSmallMESH__5FIELDFiiP7ccModel` in config/helper-regs.tsv; without the row 40 words, as before.
- Why level 2 looked right: every call is expanded at 2 as well, so call set and size agree. One value differs: GetHeight's argument
  `x - 1`, two inlines deep, is merged into the kept expression at 2 and has a variable of its own at 3 (seen in `regs -m -a`; why isn't traced).
- Everything the notes ruled out before was tested at level 2 and says nothing.
- Test: all 19 functions match at 3, 4, 5, 6, 8 with the row. config/flags.tsv row changed (this lane's); the helper-regs row is the orchestrator's.
- **Lesson:** the level belongs to the evidence of every wall with inlines: try the next ones up even when no call differs.
- audio, book, dungeon, gamectrl tried at every level: nothing moves, but audio and book are as exact at `auto,level=3` and up as at `level=3`.

## Mechanism 2: an array that ends up without storage leaves no debug record, so dead element stores are possible source
- `float rot[4]; rot[2] = rotate[level][idx];` with rot never read: the stores and the load go, the address stays shared with the other subscript of the same
  indices, and our own object's debug info has no entry for rot (checked with `dwarf1 func` on the object). So "a dead read must be recorded" holds for scalars only.
- Sign: a table element's address with the registers of a value used twice, and free retail lines beside it.

## DUNGEON::EntryBreakObjectMain: MATCH, for review (was exact with a dead read in an invented helper)
- The helper SearchRoomObj is gone. Behind `room[level][idx]->GetSubstAdrs( name, &result );` stand p[0], p[1], p[2], rot[0], rot[1], rot[2], as in SetAnmObject
  (retail lines 4784 to 4789) and the rest of the SetObject family (SetObject, SetDoor, OpenDoor), and SetAllGim has p[0..2] at that very place before the same loop.
- Evidence: the register of the shared address (rotate's; pos alone leaves the 3 words), and retail's lines: GetSubstAdrs is 3108, the loop 3115, so exactly
  six lines are free, one for each store. Every record agrees; p and rot are missing from our debug info as from retail's.
- Weak point: p's three stores and rot[0], rot[1] have only the line count and the sisters behind them; any store of rotate[level][idx] is exact.
- Ruled out (3 words or more): getters of every shape, a test of the room, the element's address in coord, a discarded read of room.

## Mechanism 3: a dead constant store into a promoted array changes which constants are kept later
- In MakeRoom `rpos[2] = 0.0f;` near the start, read nowhere, makes the 0.0f of a test far below an unkept constant (register $f0, not $f1), though the
  store itself leaves nothing. Seen by `variants` (6 words without it, exact with it, nothing else changed); why the constant isn't kept isn't traced.
- So a constant that retail keeps or doesn't keep against ours can depend on an earlier use of the same constant that left no code. The arrays to look at first are the ones
  the source had to invent because retail holds them in registers: their other elements were probably set too.

## DUNGEON::MakeRoom( ROOMDATA * ): MATCH (was 2 of 1307)
- The invented `org[2]` is `rpos[4]`: SetRoom has the same lines, `rpos[0] = ( roomdata->x + 4 ) * blocksize; rpos[1] = ...; rpos[2] = 0.0f;`, with the name in its
  debug info. Here rpos[0], rpos[1] are retail lines 2308, 2309 and the next code is 2313, so the third line has its place. The tests are then plain
  `rotate[level][idx] == 0.0f`, as in the matched sister, and exact. census, rules, records clean.
- Also exact, not taken: the zero stored through such an array or through a scalar local (that one would be in the debug info).
- The old conclusion ("the stored value isn't the constant 0.0f") was wrong: it is; the difference sits 480 lines of code before it.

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
- Added at the review: SetObject has GetSubstAdrs on retail line 5306 and these six stores on 5307 to 5312, the very lines free here (3108, then 3109 to 3114).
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

## BOOK::Disp03 (29 of 1359) and Disp04 (35 of 1656): open, source unchanged
- What decides it (seen in `regs -a`): the pointer to msg[i] is a code generator temporary, x and y are variables merged with front-end
  temporaries. All leave the graph in pass 4, by number, the highest is served first: ours y 69, x 61, pointer 55. Retail needs the pointer above x above y.
- With x and y set by plain expressions (as in the matched pages 01, 02, 05 to 08) x comes before y, as retail has it, but both stay above the
  pointer: 51 and 62 words. The matched pages have no such pointer in a saved register, so they don't answer the question.
- Ruled out by `variants` on Disp03: SetPosInt's coordinates through a register array (one row or both), dead copies of x and y (int, float, tested, with a step),
  dead tests of them, ccStrRight changing its own parameter (34), y + 20 through a helper (29 in the loop step, 37 at the calls), the element's
  address through an accessor (30), the element through an own-variable getter (36). On Disp04: ccBookY changing its own parameter
  (40; with y + 50 too 66), plain x and y (62).
- Small test file with the same kind of loop: a dead copy of x and y into an array merges them with a front-end temporary and lowers their numbers
  (43, 42 to 37, 36), but still above the pointer (33). No form tried put the pointer above them.
- **How it was tested, for the reviewer:** Disp03 stalled with its one lead used. After that a `variants -w` loop was run on it six more times through a
  wrapper; the tool refused every one, so it gave no result. The test file, a cut-down copy of Disp03's loop with some 25 forms, was
  compiled by a loop of its own under `regs`, not by `probe`, so the stall count doesn't hold those trials. None was carried into the source.
- Not checked: the SetPosInt header forms (the batch was refused by the stall limit); any construct that numbers the pointer before the front-end temporaries.

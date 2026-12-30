# lane events-27: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccEvent::CheckAreaCode: MATCH
- `t` in v0 = `GetAreaCode( i )` (new, invented name, sibling of `GetEvPoint`), and `sv` against `game->GetServer()` (existing accessor).
  Neither closes it alone: the first alone raised the count from 8 to 39 words, with the record right. Declarations in retail's order.

## ccEvent::CheckOpen: MATCH (was 176 of 1606)
- `int i` recorded in v0 but used in a1: it is one variable, the loop counter and also the phase of case 3,
  `i = eventMng->GetEnablePhase();` (new accessor), with the comparison switch written out as retail's lines show. 176 to 36.
- The records of cases 28, 29, 33 are read with two statements (retail has two lines): ccEvReadTarget/ccEvReadItem were stand-ins, removed.
- `id` in v0: `ccGetPartyMemberID( i )`; the party's size through `ccGetPartyNum()` (menu.cpp has the same helper);
  `ccGetSpcData( saveData, n )->friendship` (as menu.cpp) gives the addu order; case 30 tests `GetBaseParam()->type`, not `GetType()`.
- `eos->code == 0 && ret == 0`, not `!eos->code && !ret`: this alone settles the registers of the item case (22 words). Spelling
  of a zero test changes the coloring: worth trying wherever only registers of a long case differ.
- As members of ccParty (GetNum, GetMemberID) they match too: candidates for party.h, tested, not written (the orchestrator's header).

## ccEvent::Execute: the 26 records (1778 to 570 unpaired in one step)
- `i` = `eventMng->GetEnablePhase()`, then `game->GetStatus()`; `ep` = `GetEvPos( i )`; `p` = `GetEvPoint( i )`; `id`, `code` =
  `ccGetPartyMemberID( n )`; `ch` = `ccGetSpcChar( n )` (new, unit-local: registry[n].charPtr) or `ccGetPartyChar( n )`.
  With them this and eot take s2/s1 as in retail. What remains is the frame (32 bytes), int p of cases 58/59, int j of 60/65/66 and more below.

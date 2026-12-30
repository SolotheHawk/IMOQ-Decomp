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

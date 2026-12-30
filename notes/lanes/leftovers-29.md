# lane leftovers-29: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccThStaffRollLine::SetLink: MATCH (was 5 of 68)
- The layer goes through a getter and the kanji through the existing setters: `kanji.SetLayer( GetSetLayer() ); kanji.SetKt( 3 );`
  (GetSetLayer invented, stfroll.h). The getter's value is an inline temporary, numbered below the constant 3, which then takes v1.
- Getter with plain member stores stays at 16 words: it needs SetLayer too (tried: get-both, get-second). Only one of the two
  loads needs it (get-second-set also matches); both written for one spelling.
- stfroll records: Build, Draw, StopChar and the line table's constructor cleared by getters of the line's buffers and table.
  Left: ccThStaffRoll `tsm`, Except `a`/`orgnStrBuffer` (swapping their declarations or assigning in one expression stays exact;
  not tried further, no open function hangs on it).

## Audio_control::SimplePlayStream: open (7 of 82)
- The helper is now the thread start alone (`ccStartStreamThread()`, invented) with `tsmStrm->SetParam( 0, num )` after it:
  retail has the store four lines below the call, and ccEventStream, ccThBook and SimplePlayStream all record the thread v0.
  Same words either way. regs: ccs two neighbours more or tsmStrm two fewer (num would then be served before tsmStrm).
- Ruled out (variants, two rounds): inline waits for the stream / its state / the thread's end, state readers of int and bool,
  GetParam, `!( ... )` loop conditions. ccEventStream (evmng.cpp, matched) records tsmStrm v0 where ours is s0: the same helper
  belongs there (not the lane's unit; a header for it would be stream.h).

## videoCallback: MATCH (was 4 of 75); pcmCallback's records all agree
- The declaration order is the debug listing's reverse (rb first) and `rb = (ReadBuf *)data` (no getter). With the source's old order
  (rb last) rb was numbered below ps1 and the merged variable lost ps1's number. Earlier "declaration orders" had not been tried with
  the getter gone at the same time. **Check elsewhere:** a unit whose scaffold declarations are in the listing's own order.
- pcmCallback: same order; `ps0 = ccCbData( str ); ps0 = ccCbWrap( rb, ps0 + 4 )` (ccCbWrap invented), `s0 = ccCbRest( rb, ps0 )`.
  All 11 records agree (they did not before), bytes unchanged.
- Left in mpeg.cpp records: readMpeg (writerest, ctrlmask), viBufAddDMA (index/consume): not connected to an open function.

## ccDeleteCmnd: open (33 of 111), nothing gained
- Declaration order reversed to the listing's reverse (cmndt first): no change. regs: the merged variable is cmndt with the three
  advance temporaries; retail has cmndt unmerged or with 26 neighbours. Probe (small walk, same shape): the link load takes v1 and
  cmndt a0 for for/while/goto/return forms. variants: `!= 0`, do-while (longer), store-in-if (longer), else advance, operand order.

## gamectrl records: all 23 matched functions now agree
- GetBaseParam (ccCheckTargetRange, ccCheckTargetTypeId), ccGetCondition (ccSearchNearPerson, ccThGameCtrl), game->GetField,
  ccGetSpcChar and ccStartGameOverThread (both static in gamectrl.cpp; evmng.cpp has its own ccGetSpcChar).
- ccCheckTargetRange: `if ( plw.pw && cmnd ) { pl = plw.pw;` (a kept expression, not a getter) gives pl its v0 record and register;
  the two float locals had each other's names (rd is the radians, ds the distance).

## ccSelectTarget: byte-exact, MATCH-PENDING (was 61 of 351)
- Declarations in the listing's reverse (con first): ci1/ci2 take s0/s1 (the source had the listing's own order, as videoCallback).
- `if ( !game->GetInBattle() || f < 2 )` in the last arm: the getter's temporary makes cset a1. Either test alone of the two
  inBattle reads decides it; both written.
- The 0xe0 arm: any dead store matches (fn, fn = 0, spc); only `fn = game->GetField()` also gives fn its v0 record, as
  ccThGameCtrl's own `fn` has it. Still an inferred dead statement: the orchestrator should judge it (R17). cia records v1, ours a0
  (cia from GetType() records v0).
- Ruled out: fn = game->GetField() before the field test (124), dead `if ( fn ... ) cset = 1` (longer), no arm body (225).

## ccNavi::SetRouteMainLineLink: MATCH (was 6 of 78)
- The inner loop is a label and `if ( j != 0 ) goto next;` (plain C, HeuristicType1's shape in the same file). As a `do` or
  `for ( ;; )` the loop weights line's cost to 80 and it takes s2 for s7 (regs: cost 80 to 24). Ruled out: for/while (19, longer),
  `continue` form, line initialised. Retail's alignment nop before the head is there with the goto too (the assert's).
- The declarations are now in the listing's reverse (line before start); with the goto both orders match.
- **For the reviewer:** only the saved registers show the goto. Check other register walls with a do loop.

## ccEnemyWeapon::makePacketCell: MATCH (was 18 of 266)
- ccColorToQW builds the two words in a plain `unsigned long q[2]` and stores `dst.ul128 = *(u_long128 *)q`. With a `cczQW q`
  and `dst = q` the address of s->c2 was kept from the helper's parameter and reused for makePacket's argument.
- Also exact: a cczQW member with the same body (needs enesub.h), and `*(u_long128 *)q.ul64`. Not: `dst = q`, `*this = q`,
  `dst.ul128 = q.ul128`, a pointer parameter. All other users of the helper in the unit still match.

## Disp03, Disp04: open (29, 35), nothing gained
- Locals now declared in the listing's reverse (same words). regs with pointer=s1, x=s2, y=s3 (pointer is the unnamed #55/#62):
  no one or two number changes give it; all three have >=25 neighbours, so only their numbers order them.
- `lines`: every S row is a condition split over two retail lines (`helpDisp && sel == n`, `!countOver && volumeNum == 4`,
  the loop's braces), not a missing statement.
- Disp03 variants: y+50 through ccBookY at either or both places (29), title x through helpers of four shapes (longer).
  Not tried: the same for Disp04; records of BookAddItem and ccThBook.

## Not done
- locals -m left: audio SetLength (Len/T), book BookAddItem and ccThBook, ccnavi RouteSearchByMap, enesub interpolateCell,
  mpeg readMpeg and viBufAddDMA, stfroll ccThStaffRoll and Except, uprollstr ccConditionIconNum, CtrlAll, DrawAll. None hangs on
  an open function.

## Review at merge (orchestrator)
- SetRouteMainLineLink's goto accepted: plain C, HeuristicType1's shape, and regs asked for a cost without the loop's weight before it was tried. Only registers show it.
- ccSelectTarget stays MATCH-PENDING: the dead statement is inferred and cia's record (v1, ours a0) still differs.

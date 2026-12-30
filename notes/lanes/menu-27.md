# lane menu-27: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## FacePanelDisp: matched
- `hsx + 16.0f` was wrong arithmetic: retail adds 16 to the register that already holds `hsx + 6.0f`, so the font sits at `hsx + 6.0f + 16.0f`. The word at that place looked equal because only the register's content differed; the "f21 for f20" above it was the sign.
- The two colour calls on the font are `SetFontColor` (font.h), as at every other font site of the unit, not `SetSpriteColor`: that swapped font and index.
- Ruled out (variants): `hsx += 6.0f` in the call (14 unpaired), sp bar through n0 for all uses (43).

## ConditionIconDisp: matched
- con, n0, sprm, eprm and bprm are recorded in v0 by retail while the code keeps them elsewhere: each is set from an inline call. With `ccGetCondition( cmnd )` and `ccGetCharType( cmnd )` together the function is exact; either alone is worse (42, 39 unpaired), so one helper that raises the count proves nothing while another is missing.
- The three parameter getters don't move a word, but with them all nine recorded registers agree. ccGetSpcParam and ccGetEnemyParam repeat common.cpp's static inlines (a header is the orchestrator's).
- Also exact in uprollstr.cpp (not this lane's file, variant only): ccConditionIconNum with `ccGetCondition` and `GetType()`; its records are v0 as well.

## TradeMenu: matched
- base, il, tsil and isil are recorded in v0: set from inline calls. `base = cmndTargetPrev->GetBaseParam()`, `isil = saveData->GetItemList( 0 )` (the local census lacked), tsil from ccGetSpcTradeList / ccGetNpcTradeList (book.cpp's helpers, repeated here). Locals in the reverse of the debug info's order.
- The 40-entry and 16-entry loops' temporaries (a2 for v1) came right with these; what was left was a permutation of saved registers, settled by the declaration order.
- Ruled out: ccGetTpcItem in the item loop (il and tsil swap, 27).

## TradeSubMenu: matched
- `( ccGetCharType( cmndTargetPrev ) & 4 ) && base->id == 1` in place of `base->type & 4`: 37 words.
- The button is `i = ccGetRepeat()` (the existing helper: retail records no local for it); the item code of the two add/remove branches is `in`, recorded in its own register, so written out, not ccGetItemCode.
- `slt at` against an ordinary register shows which operand is on the left: `il[i].num <= temp[j + 1]`, `pr < ccGetItemPrice( ca, in )`.
- The recorded `pr` is the best price so far, `pr = 0` first: the compiler folds it to `0 <`. The invented ccCheckPrice helper was a stand-in for it and is gone.
- Ruled out: getter helpers for the id and category of an item number in the counter-item loop (15 to 20).

## TradeMenuDisp: matched (uninit row 75)
- il is recorded in s1, not v0: the last assignment in the item loop is no helper call, `il = &tsil[ts[i] * 4]`, which put `this` and il right (364 to 52 words together with GetBaseParam and the trade list getters).
- x and y are set once at the top of each panel (24, 24; 306, 24; 24, 144; 278, 144) and every position is written from them (`x + 28.0f, y + my * 20`): the constants fold, but the order of the loads is theirs. Evidence: the free line numbers at each place, and four separate order differences gone at once.
- `in` is the item code first (recorded v1), then the number shown; the first list shows its number by a conditional expression in the MakeNum call (one retail statement).
- What was left was one float pair's order (278.0f at the second cursor): uninit set 75 alone.
- ccKanjiStrcat( str, cmndTargetPrev->GetName(), 16 ) stays as it was; reading base->name there costs 2.

## RecordMenu: exact, MATCH-PENDING (one cast)
- pn and pns are recorded in v0, so both come from inline calls: `ccGetSaveResult()` (beside ccGetSavePort and ccGetSaveFile) and `ccGetResultBits( pn, mask )` for the number and the button flag. With both, and the locals in the scopes the debug info's order implies (a second `int i`, which the census lacked), all eleven recorded registers agree and 5 words were left.
- The message window's cursor goes through `ccSetMsgCursol( ccMsg, n )`: ccMsg loads before the number at all three sites. It would better be a ccMessage member (message.h, orchestrator's).
- The last 5 words: retail tests proccess for 0, then sign-extends it again for `< 100`. `100 > (short)proccess` is exact, but the member is a short already: a steering cast.
- Ruled out for it, all by variants: proccess read through int or short getters (both tests or one), helpers taking a short or int parameter with one or both tests, `(short)100`, `!( >= 100 )`, `& 0xffff`. None gives the extension without an explicit int to short conversion.
- Not checked: whether an int local or parameter converted to a short one (a helper with a short parameter called with an int) stood there; nothing in the debug info says so.

## AddSpcItemSub: matched
- vp holds the number over 99 in the first branch (recorded v0; vpn is the other branch's).
- `vpr >= vp`, not `vp <= vpr` (retail's test sits in v1, not at); DelItem takes il->num again.
- Locals in the reverse of the debug info's order.
- FOR REVIEW: `vpr = 9999999;` stands before `vpr = pr;` and is overwritten at once. Evidence: retail has a lone `lui a0,0x98` filed under line 4736, before the block of line 4741 whose line 4742 completes it with `ori s3,a0,0x967f`; `vpr = pr` is line 4739. Without the statement 35 words are left, no other source of that lui is known. It is a dead store the original's bytes and line table show, not one put in to steer; if the reviewer reads R17 otherwise, the function is MATCH-PENDING.
- Ruled out: `pr >= 10000000` in the second clamp (6).

## ccHackMenu::Draw: matched
- `req = selectCnt; if ( req )`: the free line number before the test. 31 words (req in a0 everywhere).
- sc is recorded v0: `ccGetProtectNum( info, sn )`; `n = sc; n -= setNum[sn];`.
- Setting the view is two statements with two inline helpers, `ccSetActiveLayer( layer ); SetActiveView( ccGetAnmCam( camAnm ) );`: the layer's value is kept only when the store itself is in an inline function (`ccLayer::active = layer;` written out makes the next read load it again: 4 unpaired).
- ruled out: one helper for both (camAnm loads first), a reference or pointer to the layer, a chained assignment.
- NEW FACT, project wide: the `(char *)` cast every literal passed to MakePacketStr needed is an inline helper with a `const char *` parameter that casts for the call (`ccMakeFontStr`, invented name). It also explains the array `str` here, where the cast alone would be a steering one. 27 of this unit's 28 sites are exact with it; at the 28th (the item loop of BuyMenuDisp) it swaps two saved registers, so that one keeps the cast. The function reads the global font itself: passing the font as a parameter loses the order.

## ControllerMenuDisp: matched (uninit row 5)
- Setting and clearing the window's control bits is `SetSpriteCtrl( menuWindow, 0x20, 1 )` (sprite.h's helper): constants in a0/v1 and the window in a1 come from its parameters. 34 words.
- sn is recorded v0 and the census lacked it: `sn = ccGetCamType( saveData )` before each switch, the getter beside ccSetCamType.
- What was left was the cursor's 39.0f: uninit set 5. The former note "no uninit set makes it exact" was true only beside the two causes above.

## GateMenu: exact, left MATCH-PENDING (census)
- Uninit set 3,4,8 (row kept, as for the other exact pending bodies) and one local too many: any one of the three counts in a variable of its own (`n` here) makes the body exact. With the single recorded y, y takes v0 instead of a1 (56 words, 51 unpaired).
- So retail's y has a lower register priority than one variable used in all three loops gets from us. What lowers it isn't known.
- Ruled out with y alone (`variants`): the getters without parameters or one level deeper, a getter for the town, its flag or its bit, `continue` for the nested tests, `y += 1`, `++y`, `y = y + 1`, `!y`, `y <= 0`, unsigned, long and short y, y as a reference parameter, the init from the declaration, a helper for reverseHead, i of its own for the button, `int y[1]` (43).
- A helper that counts is ruled out by the line table: each loop's lines are GateMenu's own.

## DataDrainMenu: matched (uninit row 21)
- fn is the stream frame, both drain rolls and the erosion rate; sn counts the drained enemies. That removes the three invented locals (two r, one i).
- `rand() % 100 + ccGetErosion( saveData ) / 2`: the getter is evaluated before rand and halved after it. The same getter gives ero its v0 record. ccGetDrainCount and ccGetDrainEvolution (v0 for dn and de), ccGetSpcParam (v0 for param), ccGetHalf for HP and SP, ccGetCharType for the drained target.
- `level > 1`, not `>= 2` (`slti at`); a do-while round Disp in the last case; the case blocks' locals in retail's order.
- The table is read at `[dc - 1]`: the old body read one row too far, seen once everything else agreed. The loop's i = 4 reads past the row, as retail does (`i < 5`, rows of 4).
- Not explained: tsmStrm is recorded v0 (ours s3), so ccStartThread probably went through an inline helper; retail line 8317 loads the target's id by itself (a local set from a getter, which MW doesn't record). Neither shows in the bytes.

## ccMenuCtrl::Disp: open, 3381 to 859 of 5408 words (register/schedule only)
Found (each lowered the count or removed a structural difference):
- The body's logic: `256 - ( ml->x + 2 ) * 7` for the case 11 window (the old body had * 14); the sort list walked with `while ( cmnd )`; everything from the target's HP panel on inside `GetType() & 0xe7`; n0, n1 and n2 reused for cursor, gauges, digit counts and panel alpha.
- Locals in the scopes the debug info's order gives; cmnd set in the first party loop too (retail loads it into cmnd's s1); the "new mail" count in n1.
- `ccSetSpriteColor4` hands the table entry to all four parameters, with no local for it (54 words unpaired); `ccSetSpriteAlpha4` takes an unsigned long (78); the two flashing colours change places in the calls (22).
- Accessors: GetInBattle, GetHP/GetMaxHP/GetSP/GetMaxSP/GetID in the panel's calls, SetRot for 0.7853982f, GetCmndDist.
- The stack slot at sp+240 is no local: `n0 & 0xe0` stands in all three conditions and the compiler keeps it (a probe shows it does so by itself). The line table says the same: value and test share the one line 1250. The same table puts `n0 & 0x0fbfdfff` (line 1231) and `!cursolOff` (line 1249) 18 lines apart: two nested ifs.
- That slot appears only when the length of the enemy's gauge is not in n0. In a local of its own the size, the frame and every instruction but the 39.0f load agree (865 unpaired; `diff -r`), but retail records no such local. In n1, as parked, 852 unpaired; `diff -r` was not looked at for this form.
The remaining difference: retail gives this, ml, n0, i, n1 the registers s0 to s4 in that order; ours is ml, n0, i, n1, this. So `this` has too low a priority.
Best hypothesis: AGENTS.md says a value used through an inline helper gets a higher priority, and nothing in Disp reaches `this` through one. Retail probably has a member accessor or a helper that takes the menu. Not proven.
Ruled out by `variants`: getters taking the menu for panelBure, panelFlash and still (one and two levels deep); ccPartyManager read directly; an own i for the background, mail and protect loops; an own n0 for the type tests, Exdefense, the character id and inBattleCnt; a helper for the new mail test (size differs); `variants -d` in an earlier form.
A body with an invented local `enemy` has fewer words (817, 810 unpaired): not kept, the debug info has no such local.
Not checked: uninit for the 39.0f (only worth it once the registers agree); helpers taking the menu at other places than the three above. The function is at its stall limit and its one lead is used: only the orchestrator can reopen it.

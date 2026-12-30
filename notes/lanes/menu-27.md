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

# lane menus-32: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## menu.cpp, open-coded accessors (21 functions, all exact)
- Buttons: `ScreenMenu`, `VoiceMenu`, `StrwinMenu`, `VibrationMenu`, `GateoutMenu`, `LogoutMenu`, `FairyshopMenu`,
  `NorainuMenu`, `OtonainuMenu`, `RecorderMenu`, `VenderMenu`, `PcMenu` call `ccPushButton()` / `ccPushCancel()`; `i` is
  recorded in v0 there. Evidence: register records, and the same call in some forty sister functions.
- `base` set by `cmndTarget->GetBaseParam()`, `con` by `ccGetCondition( cmnd )`, `cmnd` by `ccGetPartyChar( i )`, `id` by
  `ccGetPartyMemberID( n )`, `pn` by `ccGetPartyNum()`: records.
- The eight talks of the T menus (`ChatMenuT` ... `SkillMenuT`): `em` is set by an `if`/`else` of its own, not by
  `ccGetEvTable` (removed). Evidence: `em` has a register of its own in retail's record; retail's line table has the
  four lines of the `if`/`else`.
- `PartyInMenuT` and its two sisters: `em += waitCount + 15;` and the call are two statements (two retail lines, `em`
  changed in place); the helper `ccChangeLine` was never one and is removed.
- `StatusMenuDisp` stays open: retail records `b` in v0, but `ccGetSpcParam( cmnd )` rotates s2-s4 (140 words).
  `regs`: `b`'s temporary would have to come after `cmnd`'s. Tried without effect: a second inline level for either, an
  accessor for `equip`, `GetID()`, `GetMaxSP()`, `ccGetPartyNum()`. The plain cast is left.
- Declarations in the middle of a `switch`: the "blocks" functions declare their locals in the case that uses them, without
  braces (`case 2: int mn; int sn;`). Evidence, `ItemDepositMenu`: the debug info's order is the order in which such
  declarations are parsed, one `i` serves three cases after a loop's own `i`, and retail's line table has free lines
  right after each of those case labels. `in` and `sn` were swapped: Vol. 1 has `sn` and no loop, so `sn` is case 2's.
  Same for `ItemDrawMenu`; `ItemStatusMenu`'s second `i` and `m` belong to its last `else`.
- `PcMenu`: `msgp` restored (`msg = *msgp`, and `msg = (ccEvMsgData *)msgp` in the last branch, which has a free line there
  and is the form of `TalkMenu`); the button's `i` is declared in its `else`.
- `BuyMenu`, `BuyMenuDisp`, `SellMenu`: declarations placed as the debug info orders them. `BuyMenuDisp` counts with `in`
  first and `ins` second (declared after the first loop), and sets `strI` on a line of its own. `BuyMenu` limits `gold`
  itself (three retail lines): the helper `ccMakeGoldStr` is removed. The money is read with `ccGetGold`. The `(char *)"GP"`
  call is still needed (`ccMakeFontStr`: 5 words).
- The list windows (`SkillMenuDisp`, `ItemMenuDisp`, `ItemDrawMenuDisp`, `ImportantItemMenuDisp`, `Disp`): `n0`, `n1` (39 and
  96, the window's place), `x`, `y` and `my` (the text's) restored; every place is an offset from them, set with
  `SetPosInt`. Evidence: the recorded locals, free lines at each of the settings, constant differences that repeat from
  function to function, and the code stays exact (a plain `SetPos` of the sums loads the sprite too late). The helper
  `SetSpritePosXF` is no longer needed and is removed. `Disp`: `n0`'s record.
- Same functions: `in` counts the character's items and `ins` the bank's (they were swapped; order of declaration).
  `ItemMenuDisp`: `sid` and the sorted list's `while` loop on lines of their own; `ccGetSortRoot()` is gamectrl.cpp's
  helper, repeated in menu.cpp because gamectrl.h isn't the lane's: it should move there.

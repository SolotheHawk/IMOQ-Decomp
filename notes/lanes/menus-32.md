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

### menu.cpp, second half (commits "src: the menus' list builders ..." to "src: the last menu functions ...")

What the records mean, as learnt here (use it on other units):
- **Test on the member, then the assignment.** A local in v0 without code of its own: `if ( m->n ) { int sc = m->n; ...`,
  `if ( i % 8 == 0 ) ... n1 = i % 8;`, `switch ( info->enemy ) { default: lv = info->enemy; break; ...`. The kept
  expression gives the v0. In `lines`: our `v = m; if ( v )` is one retail line (`J`) and the next line is free or an
  extra branch. `GtNewMenuDisp` (`lv`), `ccMenuCtrl::Select`-like tests, `RecordMenuDisp`. It doesn't hold in `Disp` (`n0`).
- **A real register where ours has v0**: retail used no inline (or `?:`) for that value: `AreaItem`'s `il` is a plain subscript,
  `tbl[worldman->GetFieldAttrb() + game->GetServer() * 6]` (helper `ccGetFieldList` removed).
- **`S` rows of a matched function name merged statements:** `ItemMenu` (`in = ccGetItemCode( il );`, then the call), `ccHackMenu::Select`
  (`num1 = num0 - setNum[select];`), `ChatMenu3` (`cmndt = cmndTarget;`, formerly "nothing reads it"), `sklist[sn] = x; sn++;`.
- `T x = y;` copies a class bitwise, `x = y;` member by member (`ccCharParamElement`).
- One branch `ca = caw`, the other a sum: the local shares `caw`'s register and is recorded in v0 (`EquipmentMenuDisp`; the old
  comment about an empty branch was wrong).

By function:
- `SetSkillList`, `SetImportantItemList`, `SetPlItemList`: statements split as retail's lines, `ccGetSpcChar`, `GetImpItemList()`,
  `GetItemList( 0 )`, `ccGetPlItemList( saveData )` (invented, in menu.cpp). Helper `ccSetItemData` removed.
- `ChatMenu`, `ChatMenu1`, `ChatMenu2`, `ChatMenuDisp`, `StatusMenu`, `EquipStatusMenu`, `EquipmentMenu`, `DataDrainDemoMenu`,
  `GtRandomMenu`, `GtNewMenu`, `GtNewMenuT`, `GtListMenu`, `GtRecordMenu`, `GtHackMenu`, `TradeSubMenu`, `TradeMenuDisp`, `TargetMenu`,
  `TargetMenuT`, `ImportantItemMenu`, `TalkMenu`, `ccHackMenu`, `ccThStrParty`: declarations where they are used. Evidence:
  order of the debug info, free lines after the case labels, registers of the locals that swapped.
- `DataDrainMenu`: `r` and `ero` are declared under `case 1:` without a block, and `case 2` uses the same `r` (one record, s0).
- `TargetMenu`: `i`, not `cnum`, counts the sub-targets. `tr` starts at 0 (its record needs a first value; `spm` can be 0).
  An `i` after the second `pos` is recorded and unexplained: neutral.
- `ParameterDisp`: `xb = x + 10.0f; yb = y + 18.0f; x = xb;`: explains the order of the operands (`10.0f + x` was written
  backwards for it). Where `x = xb` stood isn't known.
- `TimeIdolMenu`: `GetTalkNum( n )`, `GetTimeIdolRank()` (invented getters of sdmng.h): records. `ccGetTalkTop`, `ccGetProtectNum`
  removed.
- `ccGetGameCnt( game, n )` (invented): records; it belongs in mother.h beside `ccGame::AddCnt`.
- Neutral locals, recorded and unexplained (no trace in the code; every one tested only by reading the lines and Vol. 1's list):
  `ix` (`ccEquipChangeMenuSub`), `x` (`BreedingMenuDisp`), `cnum` (`PartyInMenuDisp`), `il` (`GetItemMenu`), `x`, `y`
  (`FountainMenuDisp2`, `InuMenuDisp`, `GtHackMenuDisp`: positions folded into the calls, probably). `ml` and `mlPrev` of `InuMenuDisp` and `TargetMenuT`
  are set as in every sister function.
- `Disp`: `n0`'s record (v0, ours s2) stays open. Tried: `GetType()` at each of the three first uses (253 unpaired), `GetID()` (exact, kept),
  the test on `game->inBattleCnt` before the assignment (808 unpaired).

### personal.cpp

- `cp`/`cd` by `ccGetCondition( ch )` (15 functions), `tt`/`rp` by `ccGetTargetChar( ch )` (`Reconnoiter`, `SearchTarget`): records. The two
  hide each other in `Reconnoiter` (61 words with one alone).
- `CheckSolution`: `GetMessageByName( unsigned int name )` (personal.h, was `int`; `SearchHistoryMessage` takes one too): the conversion, made
  twice, is what records `nm` and `nm2` in v0. `c` is set by an `if`/`else` (four retail lines).
- `Brains`: the test is on `bodyPtr`, `bp` is set after it (v0).
- `CheckItemList`, `ConsumeItemList`: `i` is the item's number and `n` counts (registers a2/a0 were swapped by name).
- `ActInTown`, `ChatMessageNeutral`, `FollowPlayer`, `LeavePlayer`, `FollowTarget`, `FollowTargetTown`, `FollowTargetDirc`, `MoveP2P`, `CheckConditionMinus`: order and
  blocks. `FollowPlayer`'s first `n` is `PathFindingInDungeon`'s result (two retail lines), not the member's number.
  `LeavePlayer`: `dd = atan2f(); angle = RAD2DEG( dd );` (two retail lines).
- `CheckBossEntry` stays open: retail's `targetType` has a0 of its own, ours (`?:`) shares a temporary. An `if`/`else` becomes `movn` (6
  unpaired); also tried: `switch` with and without `case 1`, a value first and then the test, `unsigned` and `long` constants,
  an assignment in each arm of a `?:` (exact, same record), an initializer.

### acces, audio, mailer, webnews, savedata, DataControl, book, desktop, desktopMode, mcard, useitem

- `SetLength` (six functions of four classes): `h` is the whole height, `T` the ratio (`T = (float)( Numremit << 4 ) / h;`), `moveY` the number of steps and
  `Len` the length of one; the free height is written out twice. Evidence: the registers of all seven locals, a line of its own for the ratio.
  Open: `h` is recorded in v0 in Acces, MailList and Web, and in f1 in Audio, where the number is a parameter. Only an inline function that returns the
  height as `float` gives v0 (tried: a getter for the number, `* 16`, `<<` with and without a cast, the height written twice); an `int` one doesn't.
  In Audio such a function would be wrong. Not applied: it would exist for the record alone. `SetWebLength`'s `h`: same.
- `pn` of the save windows (13 functions): `saveSys->GetResult()`, with `GetPort()` and `GetFileNum()` new in ccSaveSys (invented; menu.cpp's three free functions removed).
- `ccMenuCtrl::RecordMenu`: `pns = pn & 0x3000; if ( pn & 0x3000 )`: the repeated expression records `pns` in v0; helper `ccGetResultBits` removed. With `if ( pns )` 154
  words differ; without the second assignment `pns` is recorded in s1.
- `SaveData_control::InfoWindow`: `lw` needs a plain getter for `ccSprite::layer` (tried in savedata.cpp: record right). sprite.h isn't the lane's. Open.
- `vector::at` returns `T *&` in MSL. With that in `include/system/mslvector.h` the records of `NewWall` (`ChangeWall`), `tempmail` (`SetPhot`) and `tempHtml` (`WebList`)
  are right and every match of the project stays (`report -d`: 0 lost). Not the lane's header: taken back, to be applied by the orchestrator.
- `Web_control::LoadHtml`: `tsm` has a register of its own in retail; only a cast (`tsm = (ccTscb *)tscb;`, as the thread functions with a `void *` parameter have) gives
  it. A same-type cast: left open. Tried: an initializer, a statement before it (1 unpaired).
- `AddMailList`: `saveData->GetMailOrder( no )` (invented getter): record. `BookAddItem`: `AddWallpaperList`, `AddBgmList`, `AddStrList` (they were
  there): one retail line; `num` and `flag` are then unread. `ccAddRequestFileListDesktop`: `GetWallpaper()`. `ccUseItemRequest`: `ccGetSpcParam( tp )`.
- `NewIconDraw`: the sums are written out (one retail line each); `tp0`, `tp1` are declared before `tp2 = 40` and unexplained (perhaps folded constants).
- `CheckPort`: reading the directory is an inline function (one retail line, 43 words, and its result at sp+252, beside `ret` in v0): `ccMcGetSaveDir` (invented). `ret`
  takes the results of `sceMcChdir` and the second `sceMcGetDir` (two retail lines each).
- `Audio_control`'s constructor, `ccMcard::Format`: order of the unread locals.

### bbs

- `DrawThreadPage`, `DrawMessagePage`, `ShowMessage`: the blinking arrow is one call (one retail line of 34 to 36 words): `ccScrollMark::Draw( y )` (invented)
  instead of a mask helper and an open-coded counter. Reading `m_setMask` once is what retail does.
- `DrawMessagePage`, `SelectMessage`: two retail lines, `m_MsgPage.Reset()` (invented, the constructor's too) and `InitThreadPage()`. `i` is then unread.
  **For the orchestrator:** `ReturnToThreadPage` in bbs.h is `InitThreadPage` expanded by `-inline auto`. With the flags `-O2,p -inline auto` (levels 2 to 6 alike), that helper
  removed and `InitThreadPage()` called in both places, all 35 functions match (without `auto` the two differ, 55 words unpaired; `flags source/bbs.cpp`). `config/flags.tsv`
  isn't the lane's, so the helper stays until the row is changed.
- `ShowMessage`, `DrawWritingMsgPage`: `rmax`, `maxline`, `sentence` hold their expressions (each on a retail line of its own); `dateY = 216` beside `dateX` (free
  line, as `DrawMessagePage` has the pair). `startLine` through a getter (register). Unexplained: `x`, `y`, `copySize`; `i`, `tx`, `ty`, `rmin`; `i`, `tx`, `vlx`, `vly`, `mx`, `y`.
- `CheckNewMessage`, `CreateViewTbl`: a `?:` (record). `SetSaveState`: `GetIndex()` of the thread and the message (records).

### menuwin, NameEntry

- `DispSquareTag`: `x`, `y` with neutral values. `DispTarget`: `ssx` belongs to each branch, `x` and `y` to the second (blocks). `DispSelectCursol`: the names `spd` and `ofs`
  were each other's (order). `ccFacePanel::Draw`: order.
- `ccNoiz::Draw`: `col` has a variable of its own in retail (v1); ours is merged with the quotient. A second assignment of `col` anywhere, dead or not, gives it
  (tried: `col = 80;` before the first `MakePacket`, where three retail lines are free: exact, record right). What it was isn't known: open.
- `KanjiDraw`: `mlist` is a `?:`; `DmyMain = m_MainAct; switch ( m_MainAct )`. `CutInBlock`: the two characters are read through `cblk[point * 2]`, `torken` is set once, on the
  retail line before the copy.

### mpeg

- `readMpeg`: written as the SDK's movie sample is laid out: `ctrlmask = 0x800` (a constant local: record v0), both rests set from `file->size` where declared, the pad test nested
  (two retail lines). Records and order right.
- `viBufModifyPts`: `ts` declared first needs `isInRange` to keep the distance in a local before the comparison (50 words to 0; `viBufGetTs` unchanged).
- `viBufAddDMA`: the block after `index` comes from an inline function (`nextBlock`, invented): record of `index`, and its operands' order (18 words to 0 with the
  right order of declarations). Open: `consume` is a variable of its own in retail; ours is merged with `read_start`. Tried: one expression in four orders (2 or 3 words,
  `read_start` in v0 for v1), `dmaIndex` with one return, with a local, unsigned.

### sdmng

- `CheckEventEntry`, `ClearEventEntry`: `game->GetField()` (record) and three nested tests (a retail line each). `SetTimeIdolRank`: `GetTimeIdolRank()` (record of `i`).
- `SetSpcItemTown`: `il0 = itemList[i]` (own register: not through the accessor), `spc = GetSpcParam( i )` (record); the locals are declared with their values where they are first used;
  the item's price is `vpr`, `pr` the money (order and blocks: `vpr` is declared before either `pr`).

### sndlib, sndSYS

- `ccSeSetParamPC`: its body is its own code (its four locals and one retail line per statement), not a call of `ccSeStepPC`, which is gone. `ccSeSetParamInu` has the
  step on one retail line: a small inline helper without the switch (`ccSeStepInu`, invented). It is not `ccSeSetParamPC( 0, ch, 0 )` expanded: that has too many statements
  (tried: 29 words unpaired).
- `ccSeOnPCStep`, `ccSeSetParamPC`: `hitAttr` needs a getter for `ccChar::hitAttribute` (tried in common.h, `GetHitAttribute()`: both records right, unit exact).
  common.h isn't the lane's: open, for the orchestrator.
- `bgmChurch`: `game->GetBlock()`; `vol` without the cast (record). `skillVoicePlay`: `if`/`else` for `skillType` (record). `ccSound::sdCommand`: `i` and `num` were each other's.
- Unexplained: `type`, `area`, `xpos`, `calcPan`'s `z` (below).

### spc, toppage

- `ccSpcChar::HitCheck`: `dd` takes the ceiling test's result (a retail line of its own, three times), the length is tested directly; `spd` by `if`/`else` (record). `msk` needs a
  getter for `ccCharHit::mask` (tried in libhit.h, `GetMask()`: record right, unit exact). Not the lane's header: open.
- `disbandSpc`: `ccGetSpcChar( listNum )`; `ccAddRequestFileListSpc`: `ccSpcManager.GetID( i )` (records). `_Normal`: `GetCommand()` (invented); `_ChangeMode`: order.

### Locals nothing read (`build/lane-unread.txt`)

A matched function's `S` rows in `lines` (one of our statements over two retail lines) name them. Explained this way, all exact:

- `ActInTown`, `ManualControl`: `dd = MoveP2P( ... ); if ( dd < ... )` (7 places; Vol. 1 keeps `dd` in f20 there). `PreviewMail`: `breakRemit = PrePos` (as its sister `PreviewRes` has)
  and `check = saveData->GetMailState( ... )`. `SubReplyMail`: `breakRemit`. `strFileOpen`: `ret` is the last `sceLseek`'s result. `SetParty`: `n = ccPartyManager.memberID[i]`.
- `calcPan`: the first angle is one retail line, without locals; `x` and `y` are the view's. `z` keeps a neutral value: `z = viewPos[2] - cpos[2];` after `y` is exact and would fill a free line (free in Vol. 1
  too), but a blank line explains that as well. A lead only.
- `bbs.cpp`, `readMpeg`, `ccSeSetParamPC`, menu.cpp's: in their own entries.
- `KanjiDraw`, `ccEquipChangeMenuSub`, `DispSquareTag`: the increments are statements of their own (a retail line each).

One look each (retail's lines, Vol. 1's register and code), nothing found: `counter` in the four `WriteList`/`WriteStrList` functions, `Null`/`flg`/`checkListNo` (`Audio_control`'s
constructor), `fn` (`ChooseMode`), `n` (`NextVertex`), `damymail`, `n`, `point`, `remitpos` (mailer), `na` (`ResWindow`), `errCode`, `i` (mcard), `MenuFlg`, `AffName` (NameEntry), `j` (`CheckHealHpSkill`,
`CheckHealParty`), `i` (`UseItem`, `getAttributeStr`, `ccStrRangeCopy`), `waitCnt` (`sewordCmd2`), `x`, `y` (`DispSquareTag`), `bp` of `ccSeSetParamPC` and `ccSeSetParamInu`. Vol. 1
records each of them in v0 (or as a folded float) as well, so its compiler dropped them too.
- `CheckHealHpSkill`, `CheckHealParty`, `UseItem`, `NormalMoveCur` and the parked `SendMessage`: the tests stand on lines of their own in retail, two or more lines apart: nested `if`s (a `&&` chain broken over
  lines would record the same; the free lines between fit the braces).

### The four parked functions

One look each at the notes and `lines`; nothing found in this lane bears on them, so no new trial beyond the nested tests above and no stall round used. All four stay byte-exact and parked.

- `SendMessage`: the sender's id, loaded on the line of `int result = 0;`, still has no form without an unrecorded local.
- `ccDecodeMpeg`, `mwBload`: one retail line for the store to `argp[0]`, 17 lines of 17 agreeing in `mwBload`. No ordinary form without the conversion.
- `MakePacket`: `S` 0, `O` 0, 48 lines against 49 (one joined `if`); nothing beside the assignment differs.

### Counts at the end, and what is left

`locals -m`: 19 of 1022 functions differ (135 at the start); `census -o`: 0 of 691 (55); locals retail records and ours lacks: 0 (29 functions).
Left outside the five lists: `lines` still shows `S` rows in 182 functions of these units (personal 65, menu 52, book 13). They are statements joined in ours, mostly `&&` chains that retail may have nested, or a
call and its test on two lines. They were read only where a listed local pointed to them. `lines` has no table for the 13 `__sinit_` functions.

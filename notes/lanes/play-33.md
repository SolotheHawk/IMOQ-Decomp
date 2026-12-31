# lane play-33: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Whole-record copies (done)
ccEvent::SetCurrentOpen / AddEntry / AddEntryMc assign the record; retail has one line for each run.

## Invented helpers that retail's lines refute (done, written out)
ccFellow IdleChat/SettleMotion/EndSkillMotion, ccPlayer SettleMotion/EndSkillMotion, useitem
ccMenuWait/ccEpitaphOpen/ccGetMsgLine, pgbreed JudgeGrowth and ccAbsShort, menu ccGetRepeat and
ccSetDrainItem, pgrider ccWorldPos (now only the position; SetLWMatrix on its own line).

## Kept though the lines look spread
- evmng ccEvCamzStep and ccCamzExtendStart: retail has 4 and 5 lines (not a helper), but written out
  the compiler reloads the rate (12 unpaired) and recomputes the addresses (7 unpaired). A local float
  array p[2] is exact but adds two lines retail lacks; `lper = lzp->rate` does not give the code.
- player SetDamageMotion (Influence): 5 retail lines, but the act is narrowed as a short argument;
  written out it needs a cast or an unrecorded local.
- mpeg ccCbWrap: written out (4 spellings) 8 words differ.
- sndlib hsMsg J rows: five statements on one retail line; macro or one line of source, no way to tell.

## Rows that are layout or a listing effect (not changed)
- `S` rows on wrapped `&&` conditions (most of what is left): retail broke the condition over more lines.
- `S` rows on if/else (menu `em = evMsgTblM1[x]`, HealPlz, CheckBossEntry targetType): with Allman
  braces our compiler files the whole if/else under one line; without braces the lines agree with retail.

## Header changes wanted (not mine)
- include/system/fade.h: `static inline int ccEntryFade( int t, int c0, int c1 ) { return
  scFadeDef->EntryFade( t, c0, c1 ); }` for ccPuccigusoStart (fd is recorded set from an inline; exact,
  tested as a local helper).
- include/source/enesub.h, ccPrimRadiate: `ccChar *GetUser() { return user; }` for
  ccGimEtc::ctrlGimRadiator (lspc).

## Helpers added for runs retail has on one line (done)
symAddLight and ccSymFire::reset (gmsymbol), SCROLL_INFO::Init (book, 4 sites), ccSpcChar::SetAI
(spc, 2), ccMenuList::Init and ccMenuCtrl::CloseStream (menu), viBufCreate, viBufEndPut,
viBufDelete, audioDecPause (mpeg; the SDK sample's names, from memory, not checked against a copy),
TakePlaces (pgbreed, 2), ccRowsHeight (acces.h). A list entry is moved whole in
ccNaviSearchNearLandmarkN. All exact; report -d 0 gained, 0 lost; mutation 3494.

## J rows left
- One-line `if`, `case` or `for` with no name or repetition to build a helper on: acces/audio
  destructors, bbs, mailer, webnews, NameEntry, mpeg ccDecodeMpeg, ccnavi, pgbreed burpEff,
  personal ChatMessageChatCmdAccept and SelectAttackSkill, DataControl/savedata (`char LV[10] = ""`
  runs and one-line `for` loops over m_KanjiPar), gmfood/gmetc spring and roll blocks (they set
  recorded locals, so not an inline helper), sndlib hsMsg.
- Which of one line, macro or helper the original had is not decided for any of them.

## S rows left
Wrapped conditions and calls, brace style (if/else), and runs whose retail lines are several where
the split form is not known or changed words (listed above for DispButton, SetRouteMainLine,
CheckBossEntry, pcmCallback, ccEvCamzStep, ccCamzExtendStart, SetDamageMotion). Not tried one by one:
ccEvGetTable lines in Execute (two retail lines each), evoActChibi2/Adult, ChatCommandHealPlz.

## Declaration order (done, except 3)
BreakMirror::Mbreak, ccDog::move, ccEventStream, ccRegisterRandomNpc, CheckOpen, Execute, CamCtrl,
UpheavalSystem, invokeTrap, ccSkillDamage (position form), both ccSkillRecovery.
Left: ccSkillDamage (character form) and ccSkillDamage2 (the listed order swaps result and hitRate,
9 words each, so something else in the body differs); TOBJ::Move (order changes code).

## Records left (locals -m)
- RouteSearchByMap nn, ccNoiz::Draw col, viBufAddDMA consume, CheckBossEntry targetType,
  LoadHtml tsm: retail has a variable of its own; splits tried on col (9 words) and consume
  (one statement: 3 words); `ccTscb *tsm = tscb` does not change the record.
- ccPuccigusoStart fd and ctrlGimRadiator lspc: header changes above.
- ControlMove dd, ccMenuCtrl::Disp n0: cause not found (Disp n0 not tried beyond reading).
- StatusMenuDisp b: ccGetSpcParam( cmnd ) gives the record and moves five other locals (141 words);
  declaration orders have nothing to try there.

## Vol. 2 `calls` rows
All read by call name: a changed parameter list (Select, ccSleepNoSleepThread, ccSaveData::Init,
CheckBossEntry, ccUseItemRequest) or code added after Vol. 2 (dtMenu->CheckMenuType() in mailer,
audio and bbs, checkCameraType, hankaku2zenkaku against strcpy, the dog classes, the vector
library). __construct_array only in ours (ccMagicCircle, ccNoiz constructors) not looked into.

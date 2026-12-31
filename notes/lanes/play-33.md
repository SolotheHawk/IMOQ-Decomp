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

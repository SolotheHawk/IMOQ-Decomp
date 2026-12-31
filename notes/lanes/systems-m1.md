# lane systems-m1: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccThFellowNNDelete (all 17): 2 words unpaired in Mutation, matched in Outbreak and Quarantine
The added test is `recallFlag` (bit 4 of the byte at 0xe1 in Vol. 3's layout, the name used by fellow.cpp's return code; not
`lostHeadFlag`'s neighbour above it): `recall = fw->recallFlag;` after `pf`, then `if ( pf != del && !recall )`. All 17 match in
Outbreak and Quarantine with this spelling. Mutation left: its scheduler hoists the `lbu` of 0xe1 above the `lw` of 0xe0
(register `a0` instead of `v1`). Tried (variants): read before `pf` / before `num`, declaration positions, initializer, `bool`
and `unsigned char` local, inline getters for the flag (and for partyFlag) in spc.h. None closes it; `recall` is an invented name.

## world_man: event areas 71 and 47 have their own records (Mutation)
`SearchEventAreaInfo` and `ccGetEventAreaInfo` return `eventAreaInfo2` (area 71 with `CheckEventFlag( 217, 62 )`) or
`eventAreaInfo3` (area 47 from volume 3 on), the names of Vol. 3's debug info; `eventAreaInfo` has 127 entries (not
defined by our source, so its values are not compared). Both records' values are Mutation's image and `port` reads them SAME.
Also closed: GetWordParamFromEvCode, IsProtectArea, ShowMap, SetActiveLayer (case 7: cloudLayer), CheckLensFlare
(`saveData->crisis == 1`), Enter (ChangeArea 1,12 from event 108), GetDungeonNum.

## Needed from the orchestrator
- `config/mutation/names.tsv`: `main 001b7230 SetLightDirection__9WORLD_MANFPf` (36 bytes, world_man.cpp; the source holds
  it, invented name; compiled object is word for word the image's function). Its one caller is at gcmn 0x5f5fb8.
- DeleteEvent deletes an event map Vol. 3 does not have (area 126, Mutation): class `EVENTAREA08` (invented name) is
  declared in world_man.cpp. Its unit (gcmn 0x416f00 constructor, 0x416fc0 destructor, 0x417030) is in no source file of ours.

## sndlib: Mutation refuses a sound whose first byte (progNo) is negative
ccSeOn, ccSeOnNote, ccSeOn3D, ccSeOn3DLoop (returns -1), ccSeOn3DNote return early; ccEvVoiceStop returns when
`ccSnd->pgRaceFlag` (0x13a); ccLoadFLStart and ccLoadResourceFL call ccEvVoiceStop when ccSnd exists. PCStep/SetParamPC/
SetParamInu play nothing for code 202. All matched except ccSeOn (3 words), ccSeOnNote (3), ccSndEvRequest (6): where
no call separates the test from the message, the image reuses the loaded byte and sign-extends it again (`dsll32 24;
dsra32`); ours reuses it directly. Outbreak matches ccSeOn with the source as it is. Ruled out (variants): `char` local,
getter in SETBL, inline helpers for the message without an `int` value. The only exact spelling found is an `int progNo`
local with `(char)progNo` at the use (an invented local and a steering cast: not taken).

## world_man, player, fellow, filelib: matched (Mutation)
Cause in common: the later games test event flag 62 of group 314 (or 217) where Infection tests `saveData->crisis`, and
they add content: a seventh and eighth layer (`cloudLayer`), a sixth root town (class `ROOTTOWN06`, invented, 0x278 bytes,
constructor gcmn 0x5fbd90, destructor 0x5fc490; its unit is in no source of ours), event area 126 (`EVENTAREA08`,
invented). `ROOTTOWN05` and `EVENTAREAB0` are 8 and 4 bytes larger than the headers had them (GO's allocations).
Field and dungeon types: `CRISIS_FIELD` (macro, invented) in world_man.cpp. `cateCDOfsTbl` has one set per volume, from
each image. Not checked: values of `eventAreaInfo` (127 entries), `eventAreaCCS` (21 entries), `eventAreaInfoNum`'s table and
the other tables of world_man that our source only declares.

## sndlib: matched (Mutation)
`ccSndStreamCtrl` (new stream codes; 112-119 became 118-125, 107 became 113), `ccVoiceRequest` (returns at once when
`rejectWavFlag` is set; three kinds take new English lines once character 1 has a talk count), `ccEvVoiceRequest` (Vol. 2
events have English voices and are skipped in parody mode), `ccPgBgmInit` (by `game->area`), `wavPlay` (the two arms of
the `outputMode` branch are the same in retail). `bgmParam` has 8 entries in all later games; `port` can't see a table
made longer. Invented names: `evVoiceDataVol2ME`, `evVoiceDataVol2SE`, `spcEventVoiceTblE`.
Open, outbreak and quarantine data: `spcVoiceData`, `spcVoiceDataE` (VOICE2 folders) and `evVoiceFileE` differ there (not
this lane's goal; not changed).

## Open (Mutation)
- `ccThFellow01Delete` to `ccThFellow17Delete`, 2 words each: retail loads the byte at 0xe1 before the word at 0xe0, ours
  after. Ruled out with `variants`: getters, declaration orders, initializers, bool and unsigned char. Outbreak and
  Quarantine match as written. Stalled.
- `ccSeOn`, `ccSeOnNote` (3 words), `ccSndEvRequest` (6): retail sign-extends `progNo` again after the negative check. The only
  exact spelling found needs an invented `int progNo` with a `(char)` cast at the use; not taken. Outbreak matches `ccSeOn`
  as written. Helpers with an `int` parameter came to 1 word (load order).
- `func_001b7230`: the source is there (`SetLightDirection( float * )`); needs its row in names.tsv (above).

## Needed from the orchestrator (added)
- `include/source/personal.h`: `ccAI::receiveDamage( int )` and `ccAI::EndOfTalk()` were declared under `GAME >= 2` (both in
  functions.tsv, personal.cpp). Header not owned by this lane.
- `ROOTTOWN06` (invented): constructor gcmn 0x5fbd90, destructor 0x5fc490, unit in none of our sources.

Not checked: the values in the `extern` tables of world_man and sndlib that our source does not define (`eventAreaInfo`
[127], `eventAreaCCS` [21], `bgmWavTbl`, the voice tables).

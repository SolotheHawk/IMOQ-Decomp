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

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

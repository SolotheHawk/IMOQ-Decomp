# lane story-m1: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccStrMsgLine ctor/dtor, ccStrMsg::Ctrl, both SetMes
- ctor, dtor, SetMes x2: MATCH in port mutation. Colour: `SetSpriteColor( kanji, 7 )` (the member `SetColor` loads the table first: 8 words).
- Ctrl: 4 words (a3/a2 for a1/a0 at the alpha store): exact once source/strdemo.cpp is in config/mutation/helper-regs.tsv
  (`helperregs -g mutation -d source/strdemo.cpp Ctrl__8ccStrMsgFv` says "exact, not in the table"). ORCHESTRATOR: add the row
  `source/strdemo.cpp	Ctrl__8ccStrMsgFv`.

## ccObjPart1070::Ctrl, ccObjPartCreate1070::Ctrl (and the two destructors, implicit)
- MATCH in port mutation. rpos: `opa *= PI / 180.0f; op->rpos = opa;` (one expression gives 2 words in f0). part1070Tbl equals Vol. 3's in
  Mutation's image (0x366f70). y/z spin are s->v1[0] and [1] here ([1] and [2] in 0580).

## Func_str0770, Func_str0780
- MATCH in port mutation with uninit rows 2,4 (config/mutation/uninit/source/strdemo.tsv): the SetFog float load order only; variants of the
  SetFog call did not reproduce it without the row.
- New helpers in strdemo.h: ccBufferShade_sc::Start( alpha, z, rate ) (invented), SetAlphaFade( end, time ) (invented).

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

## Demo functions
- Pattern: the controller of str8000 etc.; write from jp3's disasm, then `uninit -g mutation -w` for the float order. MATCH: 0932, 9003, 9204,
  9902, 3000 (and 0770, 0780).
- Func_str9903: 26 words. Registers of the inlined ccRasterNoizeSDM_sc constructor only (retail object s0, ours s2) plus one float order.
  Same with dead accessor lines removed, initialised declarations, StartFadeOut( 40 ) helper. uninit cannot fix (best flag 7: 24 words).
- MATCH (first write): 0880, 0821, 0820, 1041, 1050, 1070, 1090. ccBufferShade_sc::Start takes (alpha, z, rate, size, num): str1070 uses
  sizes 7 and 8, counts 1 and 2. ccStrPartGrp::Clear() holds what the destructor did. The sister values of param1070_* equal Mutation's image.
- OPEN Func_str0710 (stalled): 26 of 1933 words (39 unpaired), size equal. ccStrMsg has an inline constructor and SetLayer, SetAlpha,
  SetColor, SetPos, FadeIn, FadeOut, Disp (names invented); Mutation's messages have kt 2 (Vol. 3: 1) and English texts; str0710mes00p and
  mes01p stay Japanese. Left: (a) in SetPos the game keeps the half height h in a0 and the second loop's i in a1, ours the reverse, both
  places (ruled out by variants: one i or two, h declared first/at top/in a for, h as a parameter, an accessor); (b) in Disp the game reads
  the kanji into v0 for the position and again into a0 for Disp, and forms mes before loading 1.0 (ruled out: line method, pointer forms,
  str parameter, a local). Without the DispAt helper the size is 16 bytes over.
- OPEN Func_str1040: 326 of 2091 words, size equal; only callee-saved registers differ (the game: mes s2, the view in the message layer's
  constructor s3, ectrl s6, the shade's tw s7; ours each pair swapped) and SetPos's h/i and Disp as in str0710. SetPos is two methods
  (SetPosX, SetPosY): the game reads msg[msgf] again between the loops. ccStrMsgEasy's constructor, destructor, SetMes, FadeOut, Ctrl, Disp
  are inline (names invented); strMsg1040 and strMsg1040p hold four lines each. Ruled out by variants: declaration orders and initialised
  declarations, a layer local, Init/Reset helpers, msgCnt = msgf = 0, a default case.
- MATCH __sinit_mailtbl.cpp, __sinit_mailtblp.cpp: Mutation has 364 replies and 375 mails in each table. The image holds the rows; the
  initializer copies each reply into its mail (oneRes, twoRes), and its copies name the rows. The overseas table's Infection rows differ in five
  titles and one mail's place; MailTblp's in the puzzle mails' numbers and texts. Data is not compared by `port`.

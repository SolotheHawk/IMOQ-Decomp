# lane story-m1: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccStrMsgLine ctor/dtor, ccStrMsg::Ctrl, both SetMes
- ctor, dtor, SetMes x2: MATCH in port mutation. Colour: `SetSpriteColor( kanji, 7 )` (the member `SetColor` loads the table first: 8 words).
- Ctrl: 4 words (a3/a2 for a1/a0 at the alpha store): exact once source/strdemo.cpp is in config/mutation/helper-regs.tsv
  (`helperregs -g mutation -d source/strdemo.cpp Ctrl__8ccStrMsgFv` says "exact, not in the table"). ORCHESTRATOR: add the row
  `source/strdemo.cpp	Ctrl__8ccStrMsgFv`.

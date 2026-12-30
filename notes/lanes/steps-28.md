# lane steps-28: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccExpDistributor: MATCH (was 11 of 147)
- The experience of a character in play is added through two ccChar members, `short GetExp()` and `void SetExp( short )`
  (invented, include/source/common.h): `pc->SetExp( exp + pc->GetExp() )`. Retail's `addu v0,s3,v0` has exp as the first
  operand (`+=` gives the other order), and `regs` wanted one neighbour fewer for exp: with the sum formed for a helper's
  parameter one of the two temporaries of the line is numbered before exp.
- Ruled out (variants): `+=` through any helper; a plain `exp + pc->base->exp`; a returning AddExp. A free sum helper
  `int f( int a, int b )` also matches, so the spelling of the accessor pair isn't proven beyond the operand order.
- report -d: 1 gained, 0 lost. Not checked: other sites that add experience (menu.cpp) with the new members.

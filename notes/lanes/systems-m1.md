# lane systems-m1: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccThFellowNNDelete (all 17): 2 words unpaired in Mutation, matched in Outbreak and Quarantine
The added test is `recallFlag` (bit 4 of the byte at 0xe1 in Vol. 3's layout, the name used by fellow.cpp's return code; not
`lostHeadFlag`'s neighbour above it): `recall = fw->recallFlag;` after `pf`, then `if ( pf != del && !recall )`. All 17 match in
Outbreak and Quarantine with this spelling. Mutation left: its scheduler hoists the `lbu` of 0xe1 above the `lw` of 0xe0
(register `a0` instead of `v1`). Tried (variants): read before `pf` / before `num`, declaration positions, initializer, `bool`
and `unsigned char` local, inline getters for the flag (and for partyFlag) in spc.h. None closes it; `recall` is an invented name.

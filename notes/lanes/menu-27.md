# lane menu-27: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## FacePanelDisp: matched
- `hsx + 16.0f` was wrong arithmetic: retail adds 16 to the register that already holds `hsx + 6.0f`, so the font sits at `hsx + 6.0f + 16.0f`. The word at that place looked equal because only the register's content differed; the "f21 for f20" above it was the sign.
- The two colour calls on the font are `SetFontColor` (font.h), as at every other font site of the unit, not `SetSpriteColor`: that swapped font and index.
- Ruled out (variants): `hsx += 6.0f` in the call (14 unpaired), sp bar through n0 for all uses (43).

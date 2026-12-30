# lane last-31: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## SaveData_control::DrawCur: open, the cast stays (first look)
- Discs: jp1 and jp3 have `Y = laysize.y + MoveY * listNO;`, listNO loaded first, exact there without a cast (`sister`). The American edit adds `+ MoveY + 3.0f`;
  retail has free lines 476, 477 and 479 to 482, on jp3 475, 476: comments or blank lines fit as well as code.
- What the registers prove (`probe`, about 70 forms): MoveY (f2) is a common-subexpression temporary, laysize.y (f1) a code generator temporary, i.e. an operand
  forced out at once. Every form that puts laysize.y into a front-end temporary (getter, parameter, local array, structure copy, a later or earlier use of it)
  either loads it before MoveY or swaps f1 and f2. Right load order, wrong registers (`Row( laysize.y, MoveY )`, `GY() + GM() * listNO + GM()`): the closest.
- `const` is not it: a const member function, const reference, const local pointer, const-returning getter are the same as without.
- A cast node on the *pointer* does it as well: `( (SaveData_control *)this )->laysize.y`, or an implicit conversion of a derived `this` to its base.
  The class has no base in the debug info, so that is only the cast in another place.
- `variants -j`, 19 forms: none fits; + 0, * 1.0f, 3.0 (double), - -MoveY, listNO + 1, dead first assignments all differ.

## cameraMain (and cameraPosCalc): open, the cast stays (first look)
- jp1 beside our body by the older compiler: exact in the ease of the distance with the cast, 13 words worse without it (`variants -j`): the cause is as old as jp1.
- Not the uninitialized byte: `uninit` flagged sets 5; 4,5; 3,5,7,8 (the 970.0f of the difference) leave the plain body at 12 words.
- `variants -j`, 33 forms in two batches: int, double and typed constants, 1.0f / 4, minus with swapped operands, helpers taking the distance by value,
  reference, pointer or the CAMERA (9 unpaired: folded back into the plain form), a helper for the quarter or a local for the difference (6: right order, but the
  difference in a front-end temporary, f3 for f1), / 4 (2, retail multiplies).

## animEnemy: open, the conversion stays (first look)
- The same order in all three games (`sister`): destination's address, then the source. No later edit explains it.
- `variants -j`, 13 forms: a helper with the name table and the index as parameters 4 words (the table's pointer loads first), the rest 6: member and free
  helpers, a local pointer, an array reference, `*( anmTbl + anmNum )`, `*anmTbl + anmNum * 30`, `&anmTbl[anmNum][0]`. Exact: `(char *)&anmName1`, a cast again.
- A lost `const` on the table (`const char (*anmTbl)[30]`), on the index or in a struct of names changes nothing (`probe`).

## The three casts together: where the compiler makes such a node (read in the compiler, `build/mwcc.asm`)
- Implicit conversions never make a cast node between equal float types: the standard conversion (`0x4f11c7` on) skips the node when both are floats of one size;
  the usual arithmetic conversions (`0x4ef990`) return at once when the types are the same. The builder `0x4ef8a0` is called from there, from the C cast
  (`0x46bb90`), the C++ casts (`0x4fc7f5`), `long double`/pre-ANSI promotion, and switch/while-type constructs that name a type.
- The other makers of op 0x30: array decay of a `*p++` (`0x467ac1`, `0x46a730`), pointer reads in a derived-to-base conversion (`0x45f7a0`), constant folding of
  enumerators and member pointers, inline arguments and results of another *integer* type (`0x46231f`, `0x462d2a`), and the optimizer's copies of a temporary.
- So for laysize.y (float) and `970.0f - tcam.dist` (float) an operand that behaves as a cast node, and isn't a front-end temporary (the registers say it isn't),
  has an explicit `(float)` in the source as its only maker found. This is reading plus probes, not a proof that no other node type behaves so.
- cameraMain: the statements just before are `tcam.deg[0] += (short)( dv >> 2 );` and `tcam.deg[1] += (short)( ( 0x5e8 - tcam.deg[1] ) >> 2 );`, whose casts retail's
  code proves (dsll32/dsra32). `tcam.dist += (float)( 970.0f - tcam.dist ) * 0.25f;` is the third line of that pattern. The twin in CamCtrl (evmng.cpp) is exact with
  the same cast too (`variants`), so both can hold one pasted line.

## Disp03, Disp04: the mechanism behind x and y (found with gdb on the compiler: every temporary's creation, by pass)
- The optimizer's repeated expressions get their temporaries last of all (`0x4c0030`), in the order in which the *second* occurrence of each is met; a newer temporary
  has a lower number. The old note's "numbered below in every form tried" is this: x and y must be merged with repeated expressions newer than the msg pointer's.
- An expression that is only x or y in another integer type, `(unsigned int)x`, leaves no code, and when it is repeated its temporary is merged with x. With such a
  conversion inside SetPosInt (trial member in sprite.h, not kept) Disp03 gets ptr s1, x s2, y s3 with both records in v0, as retail. So the original converts x and y somewhere
  to a type of the same size, in these two pages and not in the other six (there the same change breaks the match, and retail records x and y in registers).
- **Both pages are exact with `SetPosInt( (int)x, (int)y )` at the two calls of the first loop** (`msg[i]` and `msg[i + pageIndexNum]`, the same place), and only with both arguments of both calls:
  one call, x alone or y alone leaves 29 to 59 words. A helper for those two calls with `unsigned int` parameters is exact too (an implicit conversion); one with `int` parameters is not.
  These loops are the only ones in the unit that place two texts at the same x and y, so the repeated conversion shows only here. Vol. 1 (older compiler) doesn't separate the forms.
  Rule status: a conversion that only moves registers is R17, so both are parked MATCH-PENDING. Nothing shows which conversion the original had.
- Ruled out by `variants`: `SetPos( (float)x, .. )`, `x + 0`, value helpers returning int or unsigned int, reference parameters, direct member stores, casts at curX/curY without the loop's, casts inside
  SetPosInt for the whole project (six other pages break).
- **Disp04's SP test: `if ( sp > 9999 ) { hp = 9999; }` instead of `num = 0`** (exact). All three discs give the test and the two `itoa( s0, sp )` calls three consecutive lines, so its body stood on the
  line of the `if` and leaves no code. `if ( x );`, `sp;`, a clamp after the calls, `if` around the first call: 2 to 3 words left. `hp %= 10000` is exact as well, so the wording isn't proven.
  A candidate for PROVISIONAL-STATEMENT, the user's to decide, but the page would still need the casts.
- Disp03, 04, 05, 08: retail's line table has `y += 20` as the last statement of the loop bodies, not in the `for` header; changed there, every match kept. The item loops of Disp03 (8) and Disp04 (3) do have it in the header.
- Not checked: the same conversion in units outside this lane.

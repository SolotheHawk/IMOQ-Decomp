# lane fight-33: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Records (lane-records)
- ccBoss07::Affect, ccBoss05::SendMessage: hp/mhp/shp are never assigned (retail records v0); `GetPP() >= GetMaxPP() >> 1`.
- ccBoss04::OnThinkPrediction: one retail line holds cameraGetRot..SetActiveLayer and anmEnd records v0: invented helper ccDrawPredText.
- ccBossEffMagicalBall::DrawPlasma: `c = Count % 30; if ( c == 0 )` (records v1), switch( Mode[n] ) directly, m_cbFunc test as three nested ifs (retail lines 4007-4009).
- ccBossEffBrightMagicSquare ctor: n unused; `interval = i / 2 * 10` is one retail line.
- ccBossKyvia04::Action: `HPcount = SlaveCore->HP + 20; SlaveCore->HP = HPcount;` (retail lines 731/733, record v1).
- ccEnemy::animEnemy: `lspf = ...; lspd = lspf;` at all three sites (retail 1891/1892, 1903/1904, 1933/1934), records and lines agree. The PROVISIONAL-CAST strcpy is unchanged.
- ccBoss02Slave ctor setP (retail v0): open; only an invented this-returning helper gives it, no other evidence.
- ccThEffect / ccThEffectStr: elmMngr is `ccEffectElementManager::Instance()` on Vol. 2 (0 words there) and records say so, but ours then puts data/elmMngr the other way round (7 words): tsm is not merged into data. Needs a helper for tsm that nothing else shows; not changed. Declaration forms tried with variants.
- ccBossCam::SetTransfer Len/HiLen (retail sp+80, ours $f2): open; no getter or helper evidenced.
- ccBoss03::SetupLaserShock li (retail v1, ours merged with the ternary's temporary): `unsigned`, `bool`, `short`, `% 2`, `!= 0` and assigning the index through li don't fix it.
- ccParticleCtrl::GenerateParticle i (retail v0, loop counter a2): open.

## Statements (lane-statements)

- Nested `if`s for `&&` on two retail lines where the block's line numbers leave room; chained assignments, `for`
  heads and `if ( a = f() )` forms split where retail has two lines; `d = fabs(...)` before its test (5
  OnThinkEscape). Every change keeps `match`.
- `ccBoss02::_ThinkAct` removed: retail files 12 lines under each of the two calls, so Think holds the code twice.
- particle: `CE_ADD_GENE` expanded at its 10 sites (the constructor has `S` 0). effect.cpp's `FRAGMENT_PLACE` stays:
  written out, the four Fragment functions differ by 6 words (saved registers).
- Invented helpers where one retail line holds a block: `ccLeafMark::Pause/Resume`, `ccBoss03Leaf::StartCountDown`,
  `ccBoss03::OnLeafExplode`, `ccDrawPredText`, `ccEnemySnake::insertCell` (declared in enesub.h), `setVertColor`
  (was `setColorPart`; retail has the two colour stores on their own lines), `ccInitAfterImageMngr` (boss.cpp),
  `kyviaGomora::Appear`. The names are guesses; the boundaries rest on the line tables.

## Declaration order (lane-blocks)

- `census -o` over the lane: 58 to 14 functions. `declorders -m` alone moved none (40 are block moves).
- Left: OnMagicAtk (boss01) and OnIceBreak (boss04) list the loop's locals before `allDead`, which the loop body
  needs declared; boss08_b Sybly/BodyPress/_DrawElement/RootDrain, boss08_c TeraLaser/SlaveAttack (`types i id`
  with `i` used after the block), Upheaval `_Level4` (`level` is set before the switch whose locals precede it),
  effect's Main (one `ep`): not solved. CalcCamera, moveEnemy, ccThEffect: the original's order changes the code.
  Thunder3's constructor: `clt` before `cltstr` costs the initialised declaration (36 words).

## Unused recorded locals that hold a statement's value

- Three "nothing reads it" locals are the original's intermediate, shown by two retail lines and exact code:
  `ccEnemyL::animColor` `lf = <float>; lfix = lf;` (8 sites), `ccBoss08_b::_DrawElement` `dist` (2 sites). Look
  for this first where a recorded float has a stack slot and nothing reads it.
- Ruled out: Main (effect) `vibrateOffset = sinf( ... ); pos[2] -= velocity * vibrateOffset;` (9 words).
- Still unexplained: moveEDD `ls` (case 3 has 11 free retail lines before the next label; no code to test),
  Phantom::Draw `vR` (the assignment matches but records $f1, not sp+432), LightningMissile::Draw `Spoint`
  (`= 0.0f` costs code), bosscam SetTransfer `Len`/`HiLen`, boss03 SetupLaserShock `li`, particle
  GenerateParticle `i`, ccBoss02Slave `setP`, ccThEffect/ccThEffectStr `Instance()` (exact on Vol. 2, 7 words here).

## Other splits tried

- Exact and applied: OnThinkKerse `t -= k`, dispEnemy `ltrans *=`, ctrlCell `ai =`, moveEU `lrnd`, CalcRealEx
  `PPcount--`, OnThinkLeafDrop through `proccess`.
- Ruled out by one `variants` run each: Pad_Control `ExLockFlg ^= 1`, CheckMoveCamera `cou = count`,
  affectEnemy `afp /= 10`, ccEnemyBrPart::move `lrad = cosf( lrad )`, _Generate (`h` is no retail local; through
  `v` or `s` 2 words), _DrawElement `t /= 1000.0f`, effOpenTrapBox `m` as a two-statement `if` (`if`/`else` is exact,
  but the two retail lines also fit a wrapped `?:`; unchanged), TeraLaser `offset[0] +=` (breaks 2).

## Vol. 2 (lane-witness)

- The seven `calls` rows looked at are other source or older-compiler differences on Vol. 2 (other switch arms in
  ccBoss08::Think, a constructor with a parameter in ccThKyvia04, another loop in ccParticleForceField::Calc);
  nothing taken. The `size` rows looked at (the eight smallest) are one reload or an address computed twice.

## Not checked

- lane-witness `size` rows beyond the smallest; the four other provisional statements (ccLattice::MakePacket,
  ccBoss06's and ccFallElement's constructors, ccBoss03::_GetLeafIndex) were not retried.

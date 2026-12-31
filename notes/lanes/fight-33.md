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

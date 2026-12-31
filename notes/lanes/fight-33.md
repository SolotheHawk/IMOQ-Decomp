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

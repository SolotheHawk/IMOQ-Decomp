# lane effects-32: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## strdemo: `tim` (15 Func_str*, Func_str9001sub)
Fixed. Retail records tim in a saved register, ours left it empty. Cause: ccScFade_sc::Fade/Entry took `int t` and the
frames left came from a two-argument helper (ccFramesLeft), whose result the compiler merges tim into. With
`unsigned int t` and two getters (ccGetFrameEnd, ccGetFrameNow, invented, static inline in strdemo.cpp) every record
agrees and every function is exact. Ruled out by build + `locals`: plain difference (loads in the wrong order), one
getter only (registers swapped), written-out fade, `int tim`, declaration first/in a block (tim stays empty).
Elsewhere: ccStream has no frameNow/frameEnd accessor; libccs2.h (not mine) is where GetFrameEnd/GetFrameNow belong.

## strdemo: SetObj `l_tbl`
Fixed: set from the new accessor ccEventObj::Tbl() (invented), also used at `evobj->Tbl()->type`; record clears.

## strdemo: unread rn/fd/bs/br/sd reads
Genuine: every stage thread fetches the controller's effects, used or not; Vol. 1 records the same ones empty
(`sister -l jp1`) and in Func_str9001 uses them where the body now sits in Func_str9001sub. Left.

## strdemo: `opa` (ccObjPartCreate0580::Ctrl, ccEffPart0580::Create)
Unexplained: retail records it at sp+frame (no storage) in both Vol. 1 and ours; `lines` shows no free line. Left.

## strdemo: Ctrl `num` record (open)
Retail's line 3191 holds birthCnt1/birthCnt2/rnum/num, and num is recorded empty. A helper returning
`(birthCnt1 >> 12) + rnum` clears the record and is exact, but it exists only for the record: not applied. Tried by
build + `locals`: a helper with rnum inside (not exact), a >>12 helper, swapped operands, `num +=` (record unchanged).

## bosseff: records (manager, splines, MagicalBall, HellSpecialExpress, StarDustFlash)
Fixed, every one exact and every record agreeing (`locals -m`): tbl via ccBossEffManager::GetEffTbl, mode via
ccBossEffCinemaFade::GetMode, T2 via a square (ccSq), trans via ccAnmGetTp, abgr/scale via ccGetBossBlurColor/Scale,
StarDustFlash's v via GetEScale. StarDustFlash also had a second v (case 3: the rise of a star, two statements on two
retail lines; Vol. 1 has its own v there). Helper names invented. Not found: the form of the m_cp rise above it
(two retail lines; `v = ...; m_cp[2] += v;` with either v is 2 words off).

## bosseff: locals left as they are
- LightningMissile::Draw `Spoint`, Phantom::Draw `vR` (retail only; recorded without storage): unexplained.
  `float x = 0.0f;` emits code (both DIFF); a dead copy of another value is exact but nothing says which.
- BrightMagicSquare ctor `n` (record v0, ours v1; retail has `n = i / 2; interval = n * 10;` on one line): open. A
  halving inline clears the record and is exact, but nothing but the record suggests it; not applied. Ruled out by
  `locals`: `interval = ( n = i / 2 ) * 10`.

## bosseff: Thunderbolt ctor `PlaStr`
Fixed: `PlaStr = "particle"; Effccsc = ccStream::GetCCSAdrs( PlaStr );` Evidence: effect2's
ccThunderBoltElement ctor is the same code and does exactly that; retail has free lines between `CmpStr = ...` and the
load; record and bytes unchanged.

## bosseff: declared-and-unused strings and counters
ClutFlg (SamonRing), ANMSTR, CMPSTR (Blaze, Meteorite), CmpStr (MagicalBall::InitData), Meteorite Draw's
Spoint/Tpoint/killgp*, Meteo2::Move `v`, Transform `index`, Thunder3 `tbl`, BrightMagicSquare `height`: recorded
without storage here and in Vol. 1 where it has the function (`sister -l jp1`). Unexplained, left.
RockTower `cnt`: retail keeps `m_actCount++`'s old value in a register that nothing reads: genuine.

## effect2: records
All cleared, every function exact: ccSkill::GetCreator/GetTarget (skill.h; Tornade Level3 reads the members), existing
ccChar::GetType/GetAffectPerson, ccAnimateObject::GetTransparency/GetSpeed (invented), ccSkillAttr (invented), and
DarkSummons Main case 3: `elm = &elements->elm;` then the bat is reached through elm (the top `elm` is this pointer,
not an unread local; this makes retail's elm s1 and elements empty).
Elsewhere: any "recorded and nothing reads it" pointer beside a walking element pointer may be the same thing.

## effect2: `level = m_level` in the Tree and Soil upheaval Level3/Level4
Genuine quirk: Vol. 1's bodies gate each batch by it (`level > 0`, `>= 2`, ...); the US ones keep only the read.

## effect2: remaining unread locals
Genuine quirks: ccsc (ThunderSummons and DarkSummons ctors: the call is made, the result unread); co in
ccThunderElement's ctor (Vol. 1 uses it); scaleEnd in SummonsSystem::Main and attr in MagicCircle's ctor (their
comments say why); effThunderShock's clamp of type (compares kept, result unused).
Unexplained (recorded without storage, here and in Vol. 1 where it has the function, `sister -l jp1`): allCrash
(Convergence), elm (DarkUpheaval ctor, _Entry's sc, Goblin), deleteNum (DarkSummons), fadeEnd/scaleEnd (SoilSummons),
v/level (WaterSummons Level4), ClutFlg (RingElement), ringTex (effThunderShock).
drad and the loaded expression in ccFallElement's ctor are the PROVISIONAL-STATEMENT case; nothing new bears on it.

## effect.cpp
- ccThEffectStr: `tsm->SetDelete( ccThEffectStrDelete, 0 )` (existing helper; one retail line holds both stores).
  Not in ccThEffect: the same call is exact there too only with the stores, so it keeps them.
- ccEffect::Main `deg`: ccGetQuaternionAngle (invented), beside ccGetQuaternionAxis; record cleared.
- Open records: `tsm` (both effect threads; retail merges it into `data`) and ccThEffect's `elmMngr`
  (ccEffectElementManager::Instance() clears it but rotates two registers unless tsm is merged too). Tried by
  `locals`: initialiser, declaration order, a cast inline (tsm empty, still rotated).
- Unread `alp`, the two timed `t`, effSummonsShockWave `p1`, effSkillTornadeObjPos `tn`: unexplained (recorded
  without storage; Vol. 1 too where it has them). MainStr's three fade constants: genuine, already explained.

## particle.cpp records
Fixed: GetParam (strFlag), ccLayer::GetActive (alp), ccParticleCtrl::GetTop (gp), ccConditionEffect::GetEffect (ep),
both invented; ForceField::Calc's case 2 radius is `f2` and the drag test's speed `rr` (ours had them swapped).
Open: GenerateParticle `i` (retail empty, ours a2). Tried by `locals`: header split in two statements, a GetPMax
accessor.

## particle.cpp unread
MainStr DISP_FC/RANGE_T/NO_DISP_FC: given Main's values (sister declares the same three, with the same eight-line
opening before `ccEff *tex`; effect.cpp's MainStr is written the same way). Unexplained: ccThParticle `num`, the
condition effect's tx3, tx4, ffp0-ffp3.

## skill.cpp unread
_ccSkillRequest `ii`, NoteEventAffect `p1`-`p3`, ccGetArmsEffectAttribute `n`, FallSystem `LAG`/`TC2`/`TC3`,
UpheavalSystem `dmg`: unexplained. Vol. 1 records every one without storage too (`sister -l jp1`) and uses none
(UpheavalSystem's TC constants are used, FallSystem's only TC1). No record to go by. Left.

## kyvia records (34 to 2, all matches kept)
Fixed by accessors: `ch` in 23 functions (ccGetPartyChar, party.h); CheckDiscMove `nowFrame` in 01-03
(ccKyviaAnmFrame, invented, kyviaCore.h; its home is ccAnm in libccs2.h); BIGMegidFlame `abgr`
(ccGetBossBlurColor); Core/Gomora Affect `mhp`, `p0` (GetMaxHP, GetAffectParam); StepGomoraList `slv`
(GetGomoras, invented). Open: Move `spd` (kyvia04, kyviaGomora): a ccBoss getter of moveSpd would be the
right one, and boss.h is not the lane's. kyvia04 Action `HPcount`: retail v1, ours v0; tried by `locals`:
plain declaration, `= 0` as a statement either side of `dmyX`, `= HP`.

## Names swapped between two locals (found by comparing `locals` on all 812 functions, not by `-m`)
The code is the same; the debug record's register or stack slot belongs to the other name. Fixed: kyvia01-04 and
Core Slave (`i` outer, `sn` inner), kyvia04 LightAtk (`ff`, `Zmove`), TogetherCharPos (`TempPos`, `TogetPos`),
ccBossEffIceBreak::Draw (`r`, `dirc`), StarDustFlash::_CameraDown (`vp`, `cp`), RefrectionLaser::Draw (order and
scope of its three `i`), _EntryThunder (`i`, `n`), DarkSummons::Main (order of two `i`, `spd`/`eff`),
Func_str0580 (the two `i`). Left: DrawPlasma `c` (retail v1, ours a0; `switch ( Mode[n] )` and
`switch ( c = Mode[n] )` change nothing). Unread `flg` (four KyviaMagicDamage) and `OnFlg`: unexplained, recorded
without storage; Vol. 1 records `flg` too.

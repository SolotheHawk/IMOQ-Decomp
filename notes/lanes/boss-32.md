# lane boss-32: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Party reads in the boss files (ccGetPartyChar)
- `ch` set from ccPartyManager.memberChar[i] at all 23 sites of boss, boss01-02, 04-07, 08_b, 08_c now uses
  ccGetPartyChar( i ) (party.h). Evidence: every `ch` record in locals -m for these files cleared; report -d 0 lost.

## boss08_c eye tables
- Added ccBoss08_c::GetEyes() / GetKillerEyes() (invented; like ccBoss03::GetLeaves) and used them wherever
  slaveCtrl[0] / m_killerEyeTbl was assigned to eye/killer/tbl. Evidence: all eye/eyeTbl/killer/tbl records of
  boss08_c cleared; report -d 0 lost.

## Boss Affect functions
- mhp = GetMaxHP(), p0 = GetAffectParam( 0 ) in boss, boss02, boss03 (both), boss06, boss08_b, boss08_c (eye).
  Evidence: the p0/mhp records cleared; report -d 0 lost.

## Influence (fellow, player) and condition pointers
- ccFellow::Influence, player.cpp Influence, ccFellow::UseSkill, boss SelectTarget: GetHP/GetSP/GetAffectParam/
  ccGetCondition. In player Influence the getters are called on the ccChar parameter p, not on pw: through pw the
  body loses its match (141 words); through p all 6 records agree, pw included.

## spd in the Move functions
- ccBoss::GetMoveSpd() (boss.h) and ccBoss08Eye::GetMoveSpdB() (invented names). Cleared spd in Move of boss,
  boss02, boss03Leaf, boss05 (both), boss08Eye, CalcMasterCoord, and kyvia04/kyviaGomora Move; report -d 0 lost.

## t in the fades, roots in boss08_b
- t = transparency / setTransparency now uses GetTransparency() / GetSetTransparency() (boss05, 06, 08_b,
  08_c). All t records cleared.
- ccBoss08_b::GetRoots() (invented) for roots = m_rootTbl: all roots records cleared; boss08_b has no record left.

## boss05
- SendMessage p: GetOtherBrother( br ) (invented; two returns) clears the p record; a one-local form also did.
- ccBoss05Brother::GetBoss() (as ccBoss08Leaf-style GetBoss) for parent in Move/OnThinkEpitaph/OnThinkWave and
  the other sites; OnThinkNeutral keeps the plain cast (with the getter its record goes the other way).
- CalcRealEx b = ccGetBossParam( this ) clears b.
- SendMessage shp: OPEN. shp = GetPP() is virtual; ccGetBossParam( this )->PP and the direct personality read
  give 491 words (size). Nothing else tried.

## boss08_c
- OnThinkLaser: the living-member count uses the case's i; the laser loop sits in its own block with i and k
  (swapped i records cleared). GetAttackSlave() (invented) clears slaveType. boss08_c has no record left.

## evmng (no record left)
- Existing getters: GetEntry/GetEntryMc/GetTarget/GetAreaCode/GetEvPoint/GetEvPos/GetEnablePhase (class),
  GetServer, tscb->GetParam, ccGetSpcChar, ccGetPartyMemberID. Evidence: records cleared.
- GetSpc: int n = ccGetPartyMemberID( -code ) (n is the member's id, v0 in retail), not the slot number.

## common
- ccGetSpcParam/ccGetEnemyParam/ccGetBossParam( this or t ), ccGetCondition( this ), GetType(): all records
  cleared but one.
- ConditionTimeCount t: OPEN (retail v0, ours s0). Tried t = base->type & 7, if ( ( t = ... ) ), t = GetType()
  then t & 7 (5 words).

## bosscam SetTransfer HiLen / Len
- OPEN. Retail records them at sp+80 (set from an inline's float result). The values are plain differences of
  MoveTransfer[1] and a target (two of each order); only a helper that returns the subtraction would do it, and
  nothing else suggests one. Not applied, not tried.

## enemy files
- affectEnemy afc = GetAffectPerson(); routineEnemy lhp = GetHP(), lmh = GetMaxHP() (lifeRate = lhp / lmh), so
  lmh is explained and its comment is gone; selectTarget fart = sw->GetDist() (S1); actMove rad0 = GetMoveDirc()
  (invented); moveEG ldirc masked in a statement of its own; animColor lmod = bobj0->GetModel().
- enemyL animTexture lm: OPEN, lm = lmat->material; a getter ccMmat::GetMaterial() would be in libcc3d.h (not
  the lane's). Not tried.
- enemyL animColor lf (sp+64, a float set from an inline, nothing reads it): OPEN, not on jp1.
- enesub interpolateCell icp (v0, ours s6): OPEN. getNewCell() is a real call; only an invented insert-between
  helper (one site) would set icp from an inline. Not tried.

## boss04, boss07
- boss04 OnThinkExecPrediction: cnt and count were swapped (cnt = actSubCount, count = actCount++).
- boss07 Affect: affectType = GetAffectType(), GetAffectParam( 1 ). hp: OPEN, same shape as boss05
  SendMessage shp (the result of the virtual GetPP(), v0 in retail).

## boss04 OnThinkPrediction anmEnd
- OPEN. Already set from ccAnm::AnimateForward() (inline); retail's v0 record would need a second inline level,
  and only a pass-through on the prediction text would give it. Not tried.

## boss02
- ActionDecision: CharFlg = GetLockTargetFlg() (invented getter), record cleared.
- Pattern02: Rand = SwitchFlg = ccRand() % 2 != 0; (both records cleared).
- ccBoss02Slave ctor setP (v0, ours s0): OPEN. Moving setP = this to the first statement changes the code
  (82 words).

## boss03
- OnThinkDestroyLeaf: its recorded i (s0) is the counter of twelve _EntryLeaf( 28 ) calls; the invented
  _EntryLeaves was the same loop body and is gone. The "nothing reads it" comment with it.
- OnExitLeaf leaf (s1): both reads are plain (ccBoss03Leaf *)slaveCtrl[0], not GetLeaves().
- SetupLaserShock li (v1, ours v0): OPEN. Tried li = index; li &= 1 (4 words), % 2, != 0, if/else, folding the
  ternary into li.

## boss ExecPatternIndex
- The two swapped id records: st, tp/mat/offset, ttype/id and target/id/bAnm/ch/lastChar/i are declared in
  their case blocks. The debug listing of our object now equals retail's name for name.

## pgbreed
- dogAction "+ inu (s0)": not a finding. locals -m matches pgbreed's dogAction against dog.cpp's function of the
  same symbol (ccDog *inu, v0); pgbreed's own record (s0) agrees.
- paramCalc tmp, tmp2 (ours v0, retail a2/a3): OPEN. abs() (153 unpaired), open-coded if (14), ternary (28),
  *= -1 (14), a copy before ccAbsShort (5 unpaired, 6 words) none exact.

## pgrider
- ccPucciguso ctor: aid = id > 0 ? id + 1 : id; (record v0 cleared).
- ccPuccigusoStart fd (ours s2, v0 in retail): OPEN. EntryFade is a real call; no wrapper is known. Not tried.

## player
- SetTargetDist: tp = GetTargetChar() (invented).
- ControlMove dd (ours f23, set from an inline's float in retail at sp+80): OPEN. dd = sinf( rr ); no inline is
  known that would return it. Not tried.

## enemy animEnemy lspf
- OPEN (ours f1, set from an inline's float in retail at sp+128). Would need a helper for speed / maxSpd or
  1 + crisisRate, which nothing suggests; the function already rests on PROVISIONAL-CAST. Not tried.

## ExecPatternIndex, boss04-07
- Same structure as boss.cpp: st in case 2; ccChar *target and id in the block of cases 9-11; the choice
  number, random index, ch, chTbl, chNum, i in the if block (its int target shadows the ccChar *target).
  The never-read ccChar *target is explained: target = pattern == 9 ? targetChar : this, passed to the skill
  request (boss05 already had it). Evidence: our listing now equals retail's name for name; all four exact.
- an stays unexplained (neutral initializer), and boss06/07 keep target/bAnm-free tops.

## ExecPatternIndex, boss01, 03, 08_b, 08_c (both)
- Declaration order and case-block scope as retail's debug listing (now equal name for name; all exact).
- boss03: target and the empty `action == 9 ? 1 : 0;` stay. Tried as its source: target = action == 9 ?
  targetChar : this/0 (41 words), target passed to the call (237 words), target in both arms (50).

## Recorded locals with a use found
- ccBoss08_c::ExecPatternIndex slave: the value read from the pattern table, then passed to _SetAttackSlave.
  af and an stay unexplained (af = 1 / index = af as in the sisters is not exact here: 60 and 3 unpaired).
- ccFellow::Attack n: ai->UseItem's result, tested on the next line (sister: ccPlayer::Attack has n =
  ai->UseItem, unread there).

## List 2 (locals retail records and we lacked)
- Fixed: boss04 ExecPatternIndex target; enemy routineEnemy lmh; boss03 Leaf PreDrawAnm parent (neutral 0);
  enemy entryDrainEnemy ent (neutral 0; declarations in retail's order); enemyL animColor lf (neutral 0.0f,
  record sp+64 as retail).
- enemyD moveEDD ls (float, sp+32): OPEN. float ls = 0.0f changes code (10 unpaired); ls = 0.8f before the
  actEscape calls, as enemyA/G use their ls, 4 and 7 unpaired; ls = maxSpd 4.

## List 3 (never-read comments)
One look each: sister -l jp1 for all. Vol. 1 records the same locals, mostly without a register (v0 or a
frame slot), so it gives no use. Exceptions in Vol. 1: boss03 OnThinkLeafDrop proccess (s0) and boss08_c
OnThinkLaser allEnd (a0, a used local in ours too); Vol. 1's code gave no use for proccess that transfers.
- Explained: ExecPatternIndex target (boss04), slave (boss08_c), fellow Attack n.
- Left, no evidence of a use: boss02 dirCou, Z, Rot, Rot2 (x2), CMPSTR, n, ObjRot; boss03 target (ExecPattern),
  v, vr, proccess, i; boss04 t; boss05 p (x2), act; boss08_b an, dist, eai; boss08_c af, an (x2), id (x2), len,
  alivedNum; boss08 an, t/p; bosscam cou; boss/boss01-07 an; boss.cpp target, bAnm, conCol, limit, tcon; common
  sk; enesub six in mov2rot; fellow a; pgbreed ds, deg3, gp.
- Quirks that stay: the five shipped-bug angles; boss03 Leaf OnThinkCountDown n; enesub kick; player cmd and
  Attack's n = ai->UseItem; player/pgrider xx and conCol.

## For the orchestrator
- include/system/libcc3d.h: `ccMaterial *GetMaterial() { return material; }` in ccMmat, used as
  lm = lmat->GetMaterial() in enemyL animTexture, is exact and clears the lm record (tried with variants -w,
  then reverted). Not applied: not the lane's header.
- locals -m matches functions by symbol only: pgbreed's static dogAction is held against dog.cpp's.
- Lead, not worked through: retail's debug listing orders locals by their declarations and blocks. Comparing
  the name order (dwarf1 func, retail beside our object) finds 262 of the lane's matched functions declared in
  another order or scope, though their registers agree. It found the case-block locals and an unread local's use
  in ExecPatternIndex. locals -o only looks at parked functions.
- census: one difference left in the lane, enemyD moveEDD ls.

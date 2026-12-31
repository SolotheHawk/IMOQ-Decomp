# lane bosses-m1: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Cross-unit cause: the menu cursor is locked beside EraseCmndTarget / EntryCmndTarget
The later games write `if ( ccMenu ) ccMenu->cursolOff = 1;` (0 on entry) after most of these calls, on the call's
own source line (Vol. 3 line tables of boss04 and boss05; Infection's boss01 and boss05 line tables already have call
and store, or both brothers' calls, on one line). Added as `ccBoss::_EraseCmndTarget/_EntryCmndTarget` (boss.h, which
includes menu.h from GAME 2 on) and `ccBoss05::_Erase/_EntryBrotherTargets` (boss05.h). Not every call has it: the
plain calls in boss02 (Action, SwitchActionPattern, DmgCheckCount, one in Pattern10) and the single-brother ones in
ccBoss05::OnThinkSkill stay plain. 10 functions more in Mutation, 6 in Outbreak and 6 in Quarantine, none lost.
To search in the whole project: boss01 (explicit code), boss06 to boss08 (their calls, not checked).

## Cross-unit cause: cinema bars and camera shake
Mutation adds `if ( _g_bossEffManager ) _g_bossEffManager->OnCinemaMode( id ) / OffCinemaMode()` to the skill attacks of
bosses 2 to 5 (as Infection's boss01 has them), and `if ( checkCameraShakeRange( pos ) ) cameraShake( 2, 2, 3, 2 )` to
boss03's wave attacks. Written explicitly under `#if GAME >= 2`; retail's lines give one line per `if` (Vol. 3 Kerse).
Not searched: boss06 to boss08.

## boss04: helper that belongs in bosscam.h
`ccBoss04::ccBoss04` stores `bossCam->MaxRenge = 600` with the camera loaded before the constant: an inline setter.
`ccBossCam::SetMaxRenge` belongs in bosscam.h (not owned); it stands as a static inline in boss04.cpp until then.

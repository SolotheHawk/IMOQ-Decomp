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

## Cross-unit cause: a counted step in place of the old two
Attacks that Mutation gave a third step (DataDrain, Talk in boss05; DrainAtk in boss04) keep the count before it is
stepped (`count = actCount++`), wait one step for `count == 45` to ask for the stream, and then run Infection's second
step. Evidence: the words of each function in Mutation. Not searched: boss06 to boss08.

## boss03: the functions no disc with symbols has
`PreDrawAfterImageCB`, `PreDrawAfterImage`, `Move`, `OnThinkTransfer` and `OnThinkMagic` of ccBoss03 match, written
from Mutation's words with boss04, boss05 and `ccBoss::Move` as models. `s_boss`, `unk_52720` to `unk_5272c`, the
camera inline `ccBoss03MagicCamera` and the helper names are invented; no local census exists for these five.
`ccBoss::SetPreDrawAfterImageCB` is only declared (boss.h): retail's copy at 0x473760 is out of line and is boss.cpp's
(not owned), which still lacks it.

## boss03: func_004a5db0 is ccBoss03Leaf::OnThinkFire
It matches as `OnThinkFire__12ccBoss03LeafFv` (checked with a scratch copy of the function table): Infection's
`ccBoss03::OnFireEnd` written out in it, without the damage, which `ccBoss03::OnThinkRise` deals in this game. The
table still calls it `func_004a5db0`, so `port` doesn't count it: it needs the row
`gcmn	004a5db0	OnThinkFire__12ccBoss03LeafFv` in config/mutation/names.tsv (orchestrator's), then `port -t mutation`.

## boss03: OnThinkRise counts the first leaf twelve times
The loop that counts the leaves still hanging never steps its pointer (retail's words; the other loops of the function
do). Kept as shipped, with a comment.

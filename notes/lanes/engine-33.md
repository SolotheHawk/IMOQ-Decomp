# lane engine-33: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Tools
- `variants -j` with a header variant prints the whole function's size as its Vol. 2 count: `old_cmd` (common.sh) strips only
  `-include ...engine.mch`, and a header variant has its own `NAME.mch`, which the older compiler can't read. Not changed (tools/ isn't
  the lane's); fix: `s, -include [^ ]*\.mch,,`. The lane worked with a scratch copy that has it.
- `t->gpReg = ccGetGP()` (inline asm) ends constant folding in the older compiler, as ccVu0ZeroVector does: GoThread's Vol. 2 count of 5
  with ccSpadAlloc is that, not the source.

## thread.cpp (all records and orders clear)
- `ccTscb::GetLink()`, `SetLink()` as members (the file's static SetLink removed): seven `tscb` records; Vol. 2 the same code.
- `~ccTscb()` inline: retail's line 695 holds TerminateThread, DeleteThread, ccFree and the delete; `StepDelete()`: line 674 holds the
  count and the test. `ccSpadAlloc` in GoThread (record of `t`). Whole project and the other games unchanged.
- Kept: `&&` conditions over two lines (ccDeleteThread, ccDeleteAllThread, ccSleepThread): wrapped or nested, the evidence doesn't say.

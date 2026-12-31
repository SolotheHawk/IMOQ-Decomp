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

## A thread started with a function that takes its ccTscb (thread.h, all units)
- `inline ccTscb *ccStartThread( void (*func)( ccTscb * ), int pri, int size )`, an overload that casts and calls the real one. It clears
  the records of `tsm0`/`tsm1` (filelib, stream), `evTscb` (mother) and `tsm` (ccLoadOverlay, with SetParam/GetParam), and refutes
  `ccStartDemoThread` (strdemo): retail has its four statements on four lines; written out they are exact with the overload and 3 words
  off with the explicit cast. `ccStartGameOverThread` (gamectrl) and `ccStartStreamThread` (mother.h) were the same call.
- Against it: ccStreamLoadPlay's RequestStrPlay and RequestStrPlayGH (`pri + 2` ...) load the function's address first, in retail and
  in Vol. 2: they keep the explicit cast. A `short pri` was tried there: worse.
- Tried on every cast site of the project: all the others stay exact, and no local's record gets worse.
- For the orchestrator (units not the lane's): the cast `(void (*)( void * ))` can go in acces, boss, evmng, gmcircle, menu, mpeg, pgrider,
  sdmng, useitem, webnews, main; and `ccStartStreamThread( pri, size )` can be `ccStartThread( ccThExecuteStream, pri, size )` in audio, book,
  evmng, menu, after which the helper in mother.h goes. All of it was compiled: exact.

## stream.cpp, filelib.cpp
- `ccStreamLoadPlay::StartLoadThread()`: retail has the 46 words that start the three threads on one line in RequestStrPlay (970) and
  RequestStrPlayGH (1597). `ccRingBufferTh::GetBlockSize()`: `blocksize` in both reading threads. `rp = gzip ? rb0 : rb1` (one line, v0).
- Open: `afterEventArea` in RequestStrPlayGH (retail v0, on all three Japanese discs too). In the original's order of declarations the
  registers rotate (47 words); `regs` wants its number between AddTbl's temporaries and `tsm01`, the place of a `?:`'s or a
  several-return inline's result. Tried: a `?:` for the table, `&t[offset]`, an offset helper, the table in `strtbl`, `nowtown` or `data`, AddTbl by
  reference, with an index or stepping its parameter. It stands declared after `tsm01`, which is exact.

## Halts of the engine
- 29 `ccASSERT( condition )` have the test and the store on two lines of retail, one or two apart: written `if ( !condition ) { ccASSERT( 0 ); }`,
  as the 44 plain ones already are. The nine with one line (dungeon 1689, field 230 and 357, ungzip 137, system 546 and 548, libccs2 1215; not the
  lane's: effect, ccnavi) keep the condition in the macro.

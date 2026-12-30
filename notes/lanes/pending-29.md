# lane pending-29: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Result
No function of the lane counts. Parked bodies now declare their locals in retail's order (where exact stayed exact).

## Lead for the orchestrator: ccFileList::name as const char *
- probe: strcpy( n, l->name ) loads the source first for a `char *` member (a conversion to const char *), the
  destination address first for a `const char *` member; a cast to const char * loads the source first.
- With `const char *name` in filelib.h (one write then needs a cast: strcpy( (char *)dfl->name, cp )), the two name
  helpers of entctrl.cpp are exact with a plain strcpy( name, fl->name ): ccAddRequestFileListEntry, initEntryCCS
  (still needs aligned(8)) and ccThDrainEnemy (aligned(8), tsm casts) match without np.
- Against it: ccAddFileList, ccAddFileListOne and fileConflictCheck (filelib.cpp) then differ by the same two words
  the other way. Not adopted. Not checked: a spelling of those three that is plain with a const member.

## cameraMain (and cameraPosCalc after it)
- Records agree; lines show no helper. Plain ease: 12 words; through any float-parameter helper: 6 (registers f1-f3).
- Exact: (float) on the difference, on tcam.dist, or 0.25f * (float)( difference ). No uninit set.
- Ruled out: getters and pointer getters of dist, reference helpers, a typed constant.

## eventSub, ccEventFlagSet
- With retail's order ev = 62, tbl = 0, grp = -1 are still all exact; eot = 0 is not. A local of an inner scope
  (int n = 0;) is exact too, but retail records none. return/goto/inline end predicates do not keep the jump.

## ccSelectTarget
- cset = 1, cia = 0, cn = 0, fn = 0 in the arm are exact; only fn = game->GetField() records fn as v0 too.
- fn = game->GetField() before the field test: 124 words. cia records v1 under no spelling (GetType() tests: v0).

## ccDeleteCmnd
- Retail's order, ccNextCmnd at every site, assignment in the if: 33 words.

## SimplePlayStream
- Retail's order, a bgColor getter, GetParam, while loops: 7 words or worse.

## DrawCur
- Grouping MoveY + ( laysize.y + MoveY * listNO ) + 3.0f: 5. A helper ( MoveY, laysize.y, listNO ) returning
  top + h * n, plus MoveY: 2 (load order). Not adopted: not exact.

## kyviaGomora::Move
- const void * helper parameter: exact (no evidence against the cast). float array and sceVu0FVECTOR parameters: 11.

## Mbreak
- !( check & 0xff ): exact. check from an inline read: 6; with if/break instead of the switch: 24.
- Retail's lines 359-360 hold the whole loop body, so the switch may be an if on one line; not found.

## SendMessage
- Retail files the sender's load on the line of `int result = 0;`. const and register locals are recorded too.

## DataControl Init
- n's record is v0 = the register holding 1 and the loop counter. Accessor/setter forms without n: 9 words.

## animEnemy
- A const element type does not help: the computed source is evaluated first either way (probe).

## _GetLeafIndex, initEntryCCS
- _GetLeafIndex with retail's order: name = 0 still exact, an empty arm is not.
- initEntryCCS: without aligned(8) 31 words, also with the buffers declared inside each loop body.

## Not checked
- MainAudio_control, Func_str9000 (one new note: tim is the only record that differs, s2 retail, v0 ours),
  DrawMiniMap, MakeHill, SetCenter, ccRegisterEnemyList: earlier verdicts stand; only orders were applied where given.
- permuter and variants -d were not run.

## ccFileList::name is const char * (orchestrator, after the lane)

A plain `strcpy( buf, p->name )` forms the buffer's address first when `name` is `const char *`, and loads the source first when it
is `char *` (probe). Both name helpers of entctrl.cpp need the first order and are exact plainly with a const member. The four copies in
filelib.cpp load the source first: exact through a one-line copy helper (`ccCopyName`), whose parameter is loaded early. Every unit
compiles with the const member and no match is lost. One write through the member then needs a `(char *)` cast. The direct table's copy
doesn't take the helper. Ruled out with a `char *` member: const struct parameter, reference, getters, copy helpers, a cast to const.

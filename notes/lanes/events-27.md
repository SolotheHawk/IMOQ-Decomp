# lane events-27: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccEvent::CheckAreaCode: MATCH
- `t` in v0 = `GetAreaCode( i )` (new, invented name, sibling of `GetEvPoint`), and `sv` against `game->GetServer()` (existing accessor).
  Neither closes it alone: the first alone raised the count from 8 to 39 words, with the record right. Declarations in retail's order.

## ccEvent::CheckOpen: MATCH (was 176 of 1606)
- `int i` recorded in v0 but used in a1: it is one variable, the loop counter and also the phase of case 3,
  `i = eventMng->GetEnablePhase();` (new accessor), with the comparison switch written out as retail's lines show. 176 to 36.
- The records of cases 28, 29, 33 are read with two statements (retail has two lines): ccEvReadTarget/ccEvReadItem were stand-ins, removed.
- `id` in v0: `ccGetPartyMemberID( i )`; the party's size through `ccGetPartyNum()` (menu.cpp has the same helper);
  `ccGetSpcData( saveData, n )->friendship` (as menu.cpp) gives the addu order; case 30 tests `GetBaseParam()->type`, not `GetType()`.
- `eos->code == 0 && ret == 0`, not `!eos->code && !ret`: this alone settles the registers of the item case (22 words). Spelling
  of a zero test changes the coloring: worth trying wherever only registers of a long case differ.
- As members of ccParty (GetNum, GetMemberID) they match too: candidates for party.h, tested, not written (the orchestrator's header).

## ccEvent::Execute: the 26 records (1778 to 570 unpaired in one step)
- `i` = `eventMng->GetEnablePhase()`, then `game->GetStatus()`; `ep` = `GetEvPos( i )`; `p` = `GetEvPoint( i )`; `id`, `code` =
  `ccGetPartyMemberID( n )`; `ch` = `ccGetSpcChar( n )` (new, unit-local: registry[n].charPtr) or `ccGetPartyChar( n )`.
  With them this and eot take s2/s1 as in retail. What remains is the frame (32 bytes), int p of cases 58/59, int j of 60/65/66 and more below.
- 570 to 317: the loops of cases 60/65/66 (one variable, outer 3, inner 5), 139/140 through Get/SetEventStatus, 82 through
  SetMemberCall, `saveData->clearFlag <= vol`, `eos->code == ccGetPartyMemberID( i )`, `ccEvSetParam`, `ccEvRotSpeed`, a `ccMsgData`
  for the lines of cases 8/9, `else { ch = 0; }` in 45. Each was measured in a variants batch.
- Float order: uninit set 19,21,23,25 (third SetFrame) and 165,167,170,172,175,177,180,182,187,189,192,194,197,199,206,208,213,215,220,222
  (the EntryFlash calls of 137): with it no float load differs, and the size is retail's (9677). Taken out of the table while the body is parked.
- 317 to 305: `ccEvGetTable`, an if/return inline for the message table. It alone put `eos` of case 135 in s4 (20 spellings of the color
  setter had not). A ternary, or the flag or saveData as a parameter, doesn't. The lead came from menu.cpp's ccGetEvTable; retail's
  line table splits all seven sites.
- **Left: the frame only, 1344 against 1328.** All 305 words are stack offsets. Retail's slots: 200, 204, 208 (col), 232 (dmy), 236, 240 (case 8's
  lines), 268, 272 (case 9's), 288, 304, 332 (lv). Ours: 200, 204, 208, 228, 232, 236, 240, 256, 272, 288, 316.
  With `ccGetMsgLine` (useitem.cpp's helper) for the lines: 236, 240, 256, 272, 288, 304, 320, 348, 16 bytes too long. So the inlines a
  case expands decide the unused words, though they leave no code: the next lead is another helper's shape, not a local.
  Ruled out by count (the count drops only when the frame is right): line arrays of 3, 4 and 8, unused ccMsgData members, a helper by
  value, reference or pointer that clears an empty line (exact otherwise), table helpers with a local or with the whole number.
- The stall tool's best (83) comes from a wrong body (one `ccMsgData m` for the function: frame right by accident, 10 words too long), so it
  counted every later round as no gain. Stalled with its one lead used.
- Not checked: the slots of each of those shapes (only the count), helpers in cases 138 on (the word before sp+232).

## ccEvent::CamCtrl: 15 to 5 unpaired, open
- `GetEnemy` (still exact) reads the type through `GetBaseParam()->type`, not `GetType()`: every register of the inlined copy agrees.
- `if ( cam.vpRate )` and `if ( cam.cpRate )`, not `!= 0.0f`. **Compiler fact (probe):** `if ( x )` on a float gives `c.eq.s x,zero`,
  `x != 0.0f` and `0.0f != x` give `c.eq.s zero,x`. Uninit sets don't decide it.
- Left: one reload of `ch->base` before the id test, and the alignment nop after it. **Compiler fact (probe):** in a function with a volatile
  asm (ccVu0ClearVector here) loads are shared only along a fall-through chain of blocks, so the reload means another branch reaches the id
  test: `( a & 0x20 ) || ( a & 0x40 )` or `if ( .. ) return 1; return 0;` reloads in the inlined copy and not in the one out of line, as
  retail does. Each leaves an extra test or `li`, so the original has a form that folds away later; not found.
- Ruled out (variants or probe): nested ifs, continue, switch, empty else, unread local, base in a local, both tests in one predicate, a
  bool or ternary predicate, GetID, raw members, the loop's step in the for header.

## eventSub, ccEventFlagSet: exact, still MATCH-PENDING
- In ccEventFlagSet's `*eot == -1` block `ev = 62`, `ev = -1`, `tbl = 0` and `grp = -1` are each exact (variants, one batch), with the `for` as it is or with
  `ev = 0;` on its own line. Nothing in the bytes, the records or the line table chooses one: the line table only shows that a line lies
  between the `if` and the `break`, and that `ev = 0` has its own line. A chosen one would be a guess, so the hook stays.
- `ev++` lies on the closing brace's line in retail, as a `for`'s step does: `ev = 0; for ( ; ev < 62; ev++ )` fits, a `while` with its own `ev++;` line doesn't.
- No matched loop of src/ was found that sets its counter before a `break` in the same way (one grep over src/source and src/system).

## ccSetupGameCtrl: MATCH (was 543 of 784)
- Two causes that hid each other. (1) Float order: uninit set 1,2,3,4, the same as its neighbour ccThMother; with it the size grew by two
  words, so by words differing it looked worse (589) while the unpaired count fell from 5 to 2. (2) `game->ClearInBattle()` (new member, mother.h):
  retail holds both stores on one line and loads `game` once. gamectrl.cpp has the same helper of its own, `ccClearInBattle( g )`.
- Lesson: judge an `uninit -t` set by unpaired words, with the lines tool's J rows still open.

## ccEntryChangeCLUT, ccAnalyzeEnemyList: still exact, source corrected
- ccEntryChangeCLUT calls `GetChunk( name )` twice, not `GetChunkAdrsF( name, 0 )`: the out-of-line copy is the same, the copy inlined
  into ccThDrainEnemy isn't (12 words to 0).
- ccAnalyzeEnemyList: `eneListP` is the list's start and `registerTable` the moving pointer, as the records say (v0 and a1); ours had them the other way round.

## ccThDrainEnemy: exact, MATCH-PENDING (59 to 0 words)
- `if ( ene->ccsc2 ) { ccs2 = ene->ccsc2; ...`, the parameters through `GetParam( n )`, and ccEntryChangeCLUT as above.
- Needs a ruling on two things: cname with `aligned( 8 )` (5 words without), and `( (ccTscb *)data )->` for `tsm->` in the second half (39
  with tsm; no matched function spells it so, and a typed helper returning tsm gives 17).

## initEntryCCS: exact, MATCH-PENDING (38 to 0 words)
- Both ccsName with `aligned( 8 )`: 31 to 6 words. **Compiler fact (probe):** a local array of 16 bytes or more is aligned to 16 and placed first,
  the caller's before the inlined helpers'; smaller objects and ones with an attribute of 8 or 4 come after all of those. Retail's name
  buffers at sp+232 and sp+272 come after the helpers' ones, and 232 isn't a multiple of 16: over all recorded locals it is the only char
  array of 16 or more at such an offset. Probed without effect: typedef, struct, union, class, two dimensions, signed, initializer, reference.
  The attribute is a guess at the cause; the offset is the evidence.
- The name helpers copy through a second pointer (next entry).

## ccAddRequestFileListEntry: exact, MATCH-PENDING (6 to 0 words)
- `ent->clut = entB->clut;`: the compiler accepts an array assigned whole and copies it as retail does; the 30-char struct was a stand-in.
- In ccGetNameBossCCS retail forms the buffer's address before it loads the source name. `np = name; strcpy( np, sfl->name );` gives that;
  nothing records np, so it is a stand-in (R17). Ruled out by variants (1 word pair left each): `&name[0]`, the source in a local, the result
  of strcpy, a nested copy helper with (dst, list), (list, dst), (dst, src) or returning dst; `cp` set twice changes the size.

## ccRegisterEnemyList: open, 26 of 328, the records now agree
- `eneListP = eneList->list; registerTable = eneListP + lrk;` with the declarations in retail's order: every recorded local sits where
  retail has it, the count stays 26. ccAnalyzeEnemyList confirms the reading (exact both ways).
- Left: in the inlined ccRegisterEnemyOne (exact out of line) the entry pointer and the temporaries swap t3 and t4.
- Ruled out by variants, all 26 words: ccSetEnemyExist through a table pointer, an int pointer, an accessor, or written out in
  ccRegisterEnemyOne; the append as a helper, alone or with ccSetEnemyExist; `[n++]`; the middle-boss test in a local, through the table or as a
  ternary. Worse: no entry pointer, a setter for `exist`, the last drain call in both branches. A 200-second permuter run saved no better state.
- Not checked: a longer search; the bodies of ccGetEnemyRace and ccGetDrainId, both exact out of line.
- The stall tool's best (19) is from a variant that breaks ccRegisterEnemyOne and is too long.

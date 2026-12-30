# lane walls-29: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## DUNGEON::MakeRoom( ROOMDATA * ): open, 2 of 1307; what differs is known, its source is not
- `regs -a`, then probes of the four tests alone (same bytes as in the function): with `== 0.0f` the zero of the first test is a
  *kept* constant, shared with the `= 0.0f` stored under the second test. A kept constant gets a low number and so `$f1`; retail's
  sits in `$f0`, so it is not kept there. The third test's 90 degrees, shared with the store of the fourth, is kept in both.
  The matched sister MakeRoom( int, ... ) keeps its zero at all three sites.
- So what retail lacks is not a barrier between the tests: the value stored under the second test isn't the float constant 0.0f to
  the compiler. Writing that store as an integer zero (`*(int *)&startpos[..][3] = 0`) with `== 0.0f` tests gives retail's order and registers in
  the probe of the four tests; in the function itself that variant had 10 differing words, so the store is not simply that.
  That is a cast no evidence supports (R4/R17): not source.
- Ruled out in the probe, all still kept: the stored zero as 0, 0.0, false, -0.0f, PI - PI, 0 * PI, `( 0 / 180.0f )`, a local, a const, a static
  const, an int local, through helpers (int, float, reference or pointer parameter, a degree conversion, a clamp), next to
  `ccASSERT( 1 )`, in `do while ( 0 )`; the tested zero as int, long, unsigned, false, an enum, a product, a helper's result; the first test as `?:`,
  with an else, in a loop, through a pointer or reference. `!angle` isn't kept but compares the other way round.
- `uninit` (sets 3,11 / 5,13 / 4,12 / 3,5,11,13 and a 120 s search) changes nothing.

## ccLattice::MakePacket: exact, MATCH-PENDING (was 2 of 267)
- `n` comes from an if/else, not a `?:`: that puts its record in a1 as retail has it (`regs` hint), bytes unchanged.
- `if ( s->v1.ui32[2] > ( ptr = 0xffffffff ) || ...`: exact, and every recorded local agrees. The constant sits in v1, ptr's recorded
  register, on the condition's own line. It replaces the stand-ins ccZ/ccZMax.
- Tests (variants, all with the if/else): the same assignment to n is 2 words off (a1), to kick 104; `ptr = -1;` as a statement of its own is folded;
  `--ptr` 2; the assignment to an inline helper's own local 1 or 4; helpers taking depth and limit 4 or 5. Probe: every plain
  literal (int, unsigned, long, `~0U`, cast short/char) is folded or 64-bit.
- Weak point: nobody would guess the assignment without the bytes; the only other `li -1` + `sltu` pairs of the images are SDK code.
  The reviewer rules on it.

## FOBJECT2::SetPosition2: exact with a helper-regs row (orchestrator adds it, then unpark)
- Two causes hid each other: the locals in retail's order (xpos, ypos, j, i) alone give 9 words, the helpers' register record alone 9;
  both together MATCH (`helperregs -d source/fobject.cpp SetPosition2...`: "exact, not in the table"). No other function of the unit moves.
- What gave it away: `regs -n i` shows the machine's a0 as a neighbour of i (the later float-to-int calls); retail's a3 means a1 is taken too.
- The unit's functions before it call fptodp, dptofp, fptosi, sqrt only (disasm): none sets a1.
- Row: `source/fobject.cpp	SetPosition2__8FOBJECT2FiiiiP5FIELDP8ccStreamPcPc`

## ccBoss08::OnThinkWave: MATCH (was 6 of 331)
- An address formed as `lui v0; ori v0; addu` is a *kept* expression at its first use; later uses, and an address used once, go through
  `at`. Shown by matched code: ccBossKyvia03::ThunderDmg's first DiscPos of each block is in v0, the next ones in at.
- So the jump's setup uses &m_jumpData several times: a function of the ccJumpData *, like its sister `_calcJumpPos( float *, ccJumpData * )`,
  not a member of ccBoss08. `_setJumpData( pos, &m_jumpData, d )` (invented name) replaces the invented member `_SetJump`; every record
  agrees, rules and census clean.
- The three parameter orders tried are equally exact; `_calcJumpPos`'s order was taken. As a method of a struct derived from ccJumpData 24 unpaired,
  with a reference copied to a pointer 98.

## FIELD::SetSmallMESH: open; exact under the record only with a stand-in
- All tests with the row `source/field.cpp	SetSmallMESH__5FIELDFiiP7ccModel` in helper-regs.tsv (local, not committed). Plain body: 12 unpaired
  (one instruction and the renaming after it). `helperregs source/field.cpp` moves no other function.
- `s = model->vertexScale; h = GetHeight( x - 1, y ); SetVertexHeight( &vertexData[0], h, s, z );` for the first vertex only: MATCH. h and s are
  not in the debug info (a two-element array does it too, which wouldn't be recorded). With the same two statements at all six vertices 10 words differ:
  the scale then sits in $f1 everywhere, retail has $f1 at the first vertex and $f0 at the others, as the plain body has.
- Why: `regs -m -a` shows the first `x - 1` merged with the kept expression x - 1 (low number); GetHeight expanded in a statement of its
  own isn't merged. So the first vertex was written another way, or something before it uses x - 1 without leaving code.
- Ruled out under the record (stale verdicts retried): the height read inside the helper, helpers by vertex, by offset (x, y, -1, 0), with the model or the
  scale passed, all parameter orders, a comma, a cast, `x + -1`, a block, z initialised elsewhere, the colour written out.
- Orchestrator: no row is justified until the first vertex is explained.

## A constant local that is loaded again leaves no debug record (compiler fact, three functions)
- An `int X = 30;` the allocator can't keep in a register isn't given a stack slot: the constant is loaded (`li`) before each use, and the
  debug info of our own objects then has no entry for X either. So "a local retail lacks is invented" doesn't hold for such a constant.
- Signs: a small constant loaded into a scratch register and then used by `addu`, or by `addiu` with a second constant, where a literal
  would be folded into the instruction (`li v1,14; addu v1,s0,v1`; `li v1,30; addiu v1,v1,10`).
- `regs` lists such a local with 0 neighbours and cost 0.

## ccSkill::TornadoSystem: MATCH (was 104 of 315)
- `int START = 30;` (as above; named after the sisters' START), used by BLUR, TC1 and the ring's test. The declarations with initializers in
  retail's order put all 11 recorded locals right, spills included; the old size was one word too long.
- Last 4 words: the counts' tests are in an `else` of `if ( m_effElm && level >= 3 )`; an else-if chain and a return land the branches elsewhere.
- Test: variants start1, start2, start3, init (START used at all three places: 4 words), start1b (not in the ring's test: 13 unpaired), const (folded: 14).

## ccSkill::UpheavalSystem: MATCH (was 24 of 528)
- `TE = TS * 3 + 30`: the `daddiu 4` is the compiler's own shift of the known 2. ccEmitTime (stand-in) is gone.
- `int HIT = 14;` (invented name, no record, as above) for `li 14; addu` at both strikes; ccIsStrikeCount (stand-in) is gone.
- gp->SetPos( tPos ), the class's existing helper, gives gp the cost regs asked for (53 to 9 words, with retail's declaration order).
- The result of ccSkillDamage2 is dropped: assigned to dmg the last 9 words stay. dmg is recorded (v0) and nothing reads it: `int dmg = 0`, as the
  guide says. Damage() (skill.h) is equally exact there; the plain call was kept.
- Weakest point: dmg.

## ccSkill::SummonsSystem: MATCH (was 126 of 465); skill.cpp has no parked function left
- The two scratch flags were swapped: sp is the element's special case (0, 1, 2: `int sp = 0, FREE = 150;`, which is retail line 5743's
  `move s3,zero; li a1,150`), s only the missile's size case, declared in its block. The ID tests at the end read ID; `sp = ID` was invented.
- regs' "one neighbour more for this" was right but no help: the locals had each other's meaning. Lesson: check that a recorded local's
  declaration line fits the retail line table before anything about registers.

## ccRegisterEnemyList: MATCH (was 26 of 328); entctrl.cpp has no parked function left
- The cause was in the callee it expands, ccRegisterEnemyOne, exact out of line with either spelling: `mid = ccCheckMiddleBoss( lid );
  if ( mid >= 0 )`, two retail lines (877, 878), where ours had the call inside the test. Its record (mid in v0) agrees both ways.
- Found from the allocator: the entry pointer had exactly 25 neighbours, so it left in the second pass and got t3; it had to lose one.
- Test: variant midset exact, all other functions kept. Same 26 words: did set instead, `++n`, `n += 1`, `[n++]`, an else, `64 == type`.
- General lead: an exact function that others expand can still have the wrong statements. `lines` on it shows S rows.

## ccSystem::SetScreenModeMain: MATCH (was 545 of 569); no goal function of system.cpp left
- ccPageHeight (invented name) is a `switch` over the pixel format, `default` first, then 2, 10, 50, 58 (the GS 16-bit formats) with `break`s.
  Ours had `psm != 58 && psm != 50 && ...`, which gives the same instructions. Retail tests 58, 50, 10, 2: a switch's labels, last to first.
- Test: exact in the default build, census clean. Forms with a `return` per case, and `default` last: 44 unpaired. Retail has the 32-line
  block before the 64-line one, which fits `default` first.
- Compiler, read in the disassembly and under gdb: the block-optimization pass (0x4b1600) loops until it changes nothing. A change threads a
  branch to a jump, deletes a jump to the next block, or merges two blocks. After a change it clears the predecessor lists and builds them again; the
  delay-slot filler (0x4b1ef0) moves a target's first instruction only if that block has one predecessor in the list, else copies it.
  So the "missing last cleanup" (dead copies in ternaries, empty slots, no loop nop) is no pass switched off: something in the
  function changed in that pass. Our old body changed nothing there (breakpoints at 0x4b14e0, 0x4b1540, 0x4b15e7 on a probe: none; with a final
  `else { return; }`: one threaded branch, and the leftovers appear).
- Weakest point: how the lists end up longer after the rebuild is inferred from the probe, not traced.
- Open: retail files the second ccPageNum's product under a line of its own (1756); splitting `* 64` off doesn't change ours.

## Accessors for locals retail records in v0 (matched functions, every match kept)
- skill.cpp: all 11 records right now: GetType(), ccGetCondition( ch ), ccGetEnemyParam( tp ), ccGetBossParam( tp ) (existing helpers) and
  ccSkill::GetNext() (invented name).
- boss08.cpp: all 9: GetMaxHP() with GetAffectParam( 0 ) (either alone breaks Affect, by 5 and 7 words; together exact), GetTransparency(),
  ccGetPartyChar( i ) (existing); GetSeeds(), GetBoss() (invented names, one line each).
- lattice.cpp: ccLayer::GetActive(). dungeon.cpp: GetRoomNumber returns `unsigned char`, the type of MAP_INFO::here: its result then
  gets a register of its own, as retail records `here` (`unsigned short` is exact too, `short` isn't). ChangeClut: ccStream::GetChunk( name ).
- entctrl.cpp: game->GetStatus(), ccRandRegisterEnemy() (invented name, four sites), and `if ( objNum < 0 ) objNum = -objNum;` for a helper that was one too many.
- Left: routine__10ccEntryObjFv's ltr wants a getter for ccChar::setTransparency, which belongs in common.h (orchestrator); not tried.
  SetDoor's flag (retail v0) and SetIDOL's id (retail a1, ours v0): three spellings of the id exact, none checked for the record.

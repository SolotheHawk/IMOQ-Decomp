# lane steps-28: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## ccExpDistributor: MATCH (was 11 of 147)
- The experience of a character in play is added through two ccChar members, `short GetExp()` and `void SetExp( short )`
  (invented, include/source/common.h): `pc->SetExp( exp + pc->GetExp() )`. Retail's `addu v0,s3,v0` has exp as the first
  operand (`+=` gives the other order), and `regs` wanted one neighbour fewer for exp: with the sum formed for a helper's
  parameter one of the two temporaries of the line is numbered before exp.
- Ruled out (variants): `+=` through any helper; a plain `exp + pc->base->exp`; a returning AddExp. A free sum helper
  `int f( int a, int b )` also matches, so the spelling of the accessor pair isn't proven beyond the operand order.
- report -d: 1 gained, 0 lost. Not checked: other sites that add experience (menu.cpp) with the new members.

## ccLattice::MakePacket: 72 to 2 words, open
- `kick` is stored through `ccQW::ui32[3]`, not `i32[3]`: the debug info types it unsigned, and the i32 store gave a temporary
  that took kick's number. With it (and `v1.ui32[2]` in the depth test) every recorded local sits in retail's register. `int kick`
  would do the same, but contradicts the debug info.
- Left: `li v1,-1` comes before the load of the depth, retail after. Stall limit reached. Ruled out (variants): literal, parameter,
  static const or clip-helper local for the limit (folded away or longer), `ccZMax() < z` (5), a depth getter (4).
- n: `regs` says it isn't set from the `?:` directly; if/else gives the same code, and retail holds the statement on one line.

## ROOTTOWN01::Draw: MATCH (was 38 of 331)
- The search loop takes the model's position through a helper of its own, `ccGetObjPos( obj, p )` (invented): its temporary
  for `obj[j]` is numbered before the loop counter, which then has one neighbour fewer and is served after `this` (`regs`: the
  counter needed 24 neighbours, had 25). An accessor `ccGetObj( obj, j )->matrix[3]` matches too; which of the two levels the
  original had isn't decided. ccNearestObj stays (retail's counter has no record).

## ROOTTOWN03::DrawMap: exact with a helper-regs row (was 113 of 1004; 54 without the row)
- Needs `source/town03.cpp	DrawMap__10ROOTTOWN03Fv` in config/helper-regs.tsv (orchestrator); `helperregs -d` then says MATCH.
- The counter's one use too many was the `|=` of the flip bits: written with `SetSpriteCtrl( map[1], bit, 1 )` (sprite.h) i goes to s7.
- The last $f2/$f3 swap: the lowered y of the fourth icon goes through a helper's parameters, constant first
  (`ccIconDrop( 6.0f, y )`, invented). Written out, `6.0f + ( y )` keeps the swap. A reviewer should judge this helper: only this
  register pair shows it. town04's twin, matched, has no such line.
- Not checked: whether town01/town02's `|=` of the same bits are SetSpriteCtrl too (both match either way or weren't tried).

## ccTreeSummonsElement::Main: MATCH (was 583 of 772)
- Retail's two "missing" assignments are in the source, on their own lines: `fadeEnd = 1;` before level 3's last
  `AnimateFade()` (retail line 7397, `li a0,1`), and `allEnd = 1;` before the needle loop. allEnd's store leaves no
  instruction, but without it allEnd is live from the function's entry and can't share s0 with rootsTbl. The R36 "never set
  to 1" reading was wrong: check other functions with that reading (a value live from entry can't share a register, so an
  unexplained register for a flag means a store that left no code).

## ccSkill::SummonsSystem: open (126 of 465)
- With the locals declared in the debug info's order every recorded local is right against the others; only `this` (s0 retail,
  s3 ours) is left. regs: `this` one neighbour more (158 to 159). Ruled out (variants): Damage(), helpers for attribute,
  creator, type test, release, end, shake: none adds a long-lived neighbour.

## ccSkill::TornadoSystem, UpheavalSystem: open, unchanged
- Tornado: retail spills BLUR and TC1 into 16-byte slots (handed to inline parameters, big-28's rule), Upheaval's TE likewise.
  Helpers taking them for the count tests don't move the spill choice (variants). The shared-30 trick of the note is not source.
  Not found: which helper the original had.

## ccSkill::UpheavalSystem: 498 to 24 of 528, open (register)
- Probe: in a function with a volatile asm, `daddiu rN,zero,4` then `addu` comes from `bool b = true; b << 2` in an inline; a
  plain int local of an inline stays unfolded too (`li 14; addu`). Retail's three unfolded constants are such helpers
  (ccEmitTime for TE, ccIsStrikeCount for TC1/TC2 + 14; `bool` return and `short` count give retail's load order).
- Every instruction now agrees. Left: TC3 against s1/gp (s4/s6). Declaring TC3 last is the best order, which contradicts the
  debug listing: something else must move TC3 or s1/gp.
- TornadoSystem has the same unfolded shape; the same helpers didn't move its spill choice.

## FIELD::SetSmallMESH: 76 to 40 of 439 (one instruction with the helper-regs row), open
- SetVertexHeight scales the height in its own parameter (`h = 4096.0f * ( h / scale ); v->z = h;`): retail keeps it in $f12.
- With `source/field.cpp	SetSmallMESH__5FIELDFiiP7ccModel` in helper-regs.tsv (orchestrator) only the copy of y (`move a3,s3`)
  before the first call's `x - 1` is missing. Not a match yet, so no row is justified until that is explained.

## ccBoss02::Action: exact with two table rows, parked (16 of 964 without them)
- The first slave loop is `for ( i = 0; i < 3; i++ )` as retail's `slti v1`; `this` and `i` then agree once the camera is set
  through a setter (`ccSetSlaveCam`, invented; regs asked for one neighbour fewer on `i`).
- `helperregs -d` says MATCH with uninit set 5,13,15,22 in place; `helperregs source/boss02.cpp` says "exact, not in the table".
  Orchestrator: add `source/boss02.cpp	Action__8ccBoss02Fv` to helper-regs.tsv and the uninit row, then unpark.
- census: `float Z` is retail-only (advisory), not looked at.

## ccAISystem::SendMessage: unchanged (MATCH-PENDING, R17)
- The line table puts the sender's load on the line that clears `result`, eight lines above the time test: the original read
  it in that statement and kept it without a recorded local. No construct with evidence found; nothing tried this lane.

## Review at merge (orchestrator)
- ccBoss02::Action: Z holds the angle of the camera (`Z = ccGetDirc( targetPos, pos );`, retail lines 784 and 785); census clean.
- ROOTTOWN03::DrawMap: ccIconDrop became `ccFlipIconY( y )` (y + 6). `return ofs + y` and a helper from `- 59.0f` on match too; the plain sum stays at 4 words, 936 uninit moves included.
- ccTreeSummonsElement::Main: allEnd = 1 is proven: s0 already holds 1 from the test for case 1 where the needle loop is reached, and retail has free lines before it.
- Both helper-regs rows: no earlier function of either unit calls a double or 64-bit helper (xref).

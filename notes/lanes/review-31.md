# lane review-31: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Verdicts

| item | verdict | reason in one line |
|---|---|---|
| PROVISIONAL-PRAGMA, ten merged copies | **Replaced** (needs the Makefile patch) | the engine headers were a precompiled header built at `-O2,p`; plain in-class bodies are exact, `~ccMorpher` included |
| PROVISIONAL-NOINLINE, StoreDLNode | **Improved** | the pragma was `dont_inline`: `auto_inline off` would expand AddPacketBack, whose body is in that header |
| PROVISIONAL-VOLATILE, all five | **Improved** | a plain short loses the 16-bit wrap in this compiler, a reason for the word; a pointer to the local is exact too, so the word itself is not proven |
| UNINIT-TABLE (180) | **Confirmed**, one group **Improved** | every row needed; one more flag gives Vol. 3 in five functions; the full-screen fades were default arguments (40 functions) |
| HELPER-REGS (46) | **Confirmed** | every row needed; without the record ten functions of the same source are Vol. 3 to the word, with it 22 are |
| GOTO Func_str9000 | Unproven | Vol. 3 is identical and Vol. 1 lacks the block; 27 more forms without a label leave 5 words or more |
| R18 ccASSERT | **Confirmed** | Vol. 1 needs its nop too: sharing ends at it there (MakeFloor 206 words with, 640 without) |
| R18 ccVu0ZeroVector, ZeroMatrix | Confirmed for our compiler; Vol. 1 differs | only a volatile asm fits here; on Vol. 1 it doesn't end sharing, and neither does sqc2, which must be asm |
| R18 the other VU0, MMI, gp, sync/ei helpers | **Confirmed** | instructions with no C spelling; the sign extension inside FtoI12Int and FtoI0Int tested |
| STATEMENT ccFallElement ctor | Unproven, well supported | drad (delta rad) = 2 PI / m_elmNum is the sister case's own step; other values depending on m_elmNum fit too |
| STATEMENT BOOK::Disp04 (SP test) | Unproven | the test stands on all discs with an empty arm; the sister HP test fills hp there |
| UNIT-DECLARATION hdSynPortVol | **Confirmed** | all three discs record `unsigned int hdSynPortVol[]` for NameEntry.cpp |
| LOCAL-ALIGNMENT | Unproven as a spelling, the alignment is confirmed | only these buffers of the game sit at a multiple of 8; no plain type or context gives it |
| STATEMENT ccBoss06::ccBoss06 | Unproven, old reading refuted | a self-assignment leaves no load on Vol. 1; the pointer the table is stored through is formed on that line |
| STATEMENT ccBossEffRockTower::Draw | **Replaced** | `reserveSE1 = 1;`: Vol. 1 sets it, clears it before the loop and plays the sound behind it |
| STATEMENT NextProccess | Unproven | a value for `sel` is the only kind that fits, on all discs; which value is open |
| STATEMENT ccSelectTarget | **Replaced** | the statement is `cset = 1;`: Vol. 1 has its code; every local's record is right now |
| STATEMENT SetCenter | **Improved** | now the position within the mesh, as GetHeight takes it; fits Vol. 1 wholly |
| STATEMENT MakeHill | Unproven, old explanation refuted | Vol. 1 has no assertion there; an exact form without the statement exists, but needs a cast (a decision for the user) |
| STATEMENT DrawMiniMap | Unproven, old explanation refuted | Vol. 1 has no assertion there; something renewed subx and suby |
| PROVISIONAL-CAST: Disp03, Disp04, DrawCur, cameraMain, animEnemy | Unproven | a conversion node in that place is proven, its wording isn't: 2 to 4 other exact wordings for each but DrawCur, none plainer |
| STATEMENT ccEventFlagSet, eventSub | Unproven, much stronger | a value for `ev` in the American version only: Vol. 1 fits the plain `break` and lacks the line |
| STATEMENT MainAcces_control, MainAudio_control | Unproven | one source line, and only a test or a dead store fits; the wording follows the sister MainWebNews |
| STATEMENT _GetLeafIndex | Unproven | one source line, a value for a local; self-assignment and dropped reads ruled out |
| STATEMENT SimplePlayStream | Unproven | `ccASSERT` ruled out; a test of ccs behind the loop fits both compilers best |

## PROVISIONAL-PRAGMA: the ruling can go. The engine headers were precompiled at the game's -O2,p
- Test (scratch clone, `build/review-31/engine-pch.patch`): the inline bodies written plainly in their classes, all engine headers but `libccs2.h` in one
  precompiled header built with `-O2,p`, put before every unit. libcc3d 159 of 159, the system group 146 of 146, the whole project loses nothing;
  `check`: GATE OK, 4458 of 4462, PROVISIONAL-PRAGMA 0, xcheck 0 BAD.
- Why: the compiler keeps the settings an inline body was parsed with, in the precompiled header too. An `-O4,p` unit that emits such a copy leaves it as
  `-O2` would: unscheduled. `~ccMorpher` is the scheduled one because the compiler makes that destructor itself, in the unit (probe: exactly this pattern).
- Second, independent evidence: retail has no debug record and no line table for any of these copies. A copy from an ordinary header has both, in our
  build and in retail (`source/boss.h`, `enemy.h`, `effect2.h`, ...: 47 functions); one from a precompiled header, or made by the compiler, has neither (probe).
  No function of an engine header has records in retail. `ccKanji`'s constructor (font.h, written, in the demo and desktop overlays) has none
  either, so the game units used the same precompiled header.
- Third: retail's copy of `ccLight::CheckRange` sits in sysdrawenv's part of the system group (0x1058f0). With the body in the header that object emits one, and
  the linker keeps the first; with the body in libcc3d.cpp, as now, it can't be there.
- Settings of the header: `-O2` and `-O2,p` are exact; `-O0`, `-O1`, `-O3`, `-O4,p` leave 1 to 11 functions (libcc3d and system).
- `libccs2.h` in it: only Decode_Layer changes (two `nop`s; four wordings of GetIndexN tried), so that header, or that helper, wasn't in it.
- Needs outside this lane: the Makefile rule, and `fcheck`/`xcheck` must skip a merged copy another unit's object keeps (nine game units emit light destructors
  that call `~ccLight`, which libcc3d's kept copy expands). A prototype of all of it is in the patch.
- Not checked: which headers exactly were in it, their order, the older compiler on Vol. 1 (it refuses these units' assembly).

## PROVISIONAL-NOINLINE, StoreDLNode: it was dont_inline
- AddPacketBack's copy has no records and isn't scheduled, so its body was in the precompiled header, before StoreDLNode. Yet StoreDLNode calls it. With
  `auto_inline off` around StoreDLNode it is expanded (23 words unpaired); without a pragma the recursion is (thousands). `dont_inline` is exact.
- Ruled out earlier by reading the compiler (shape-30): size, locals, type, recursion as reasons for not expanding. Not known: how far the pragma reached.

## PROVISIONAL-VOLATILE: the word has a reason, but isn't the only exact form
- Probes: a plain `short result = (int)t; return result;` returns the integer without the wrap to 16 bits; `t = (short)( deg * k ); return t * k2;` in an inline
  calls fptosi twice and uses the unwrapped value. The angle sums need that wrap, so a programmer who saw it would write `volatile short`. This is the
  same in both compilers.
- Exact as well (code and records): a pointer or reference local to the short inside an inline helper; in RAD2DEG and the two DegToRad helpers a
  pointer in the function itself (retail records none in RAD2DEG). In DEG2RAD a pointer or reference leaves 2 words in both compilers; only a setter that
  copies its own pointer parameter is exact. `volatile` is the one plain form that fits all five.
- Not the cause (probe, about 40 forms; both compilers for DEG2RAD): unions, structs, casts through a pointer, helpers with a `short &` or `short *` parameter, `register`,
  a dead use of the address, the helper in the precompiled header at -O0 or -O2,p.
- anmctrl.cpp and snow.cpp have the same helper; one definition in an engine header is exact for both (tested), not moved here.

## PROVISIONAL-CAST: a conversion stood there; how it was written stays open
- None is explained by the precompiled header: without the cast 29 (Disp03), 35 (Disp04), 3 (DrawCur), 9 (cameraMain), 1 (animEnemy) words unpaired with it too.
- Disp03, Disp04: a member that takes `unsigned int` (an implicit conversion) is exact for both; `int one = 1; x * one` for Disp03 (not compiled for Disp04).
  Not exact: offsets of 0, a plain helper, `- 0`, a `long` parameter. Older compiler against Vol. 1: Disp04 446 with the conversion, 449 without; Disp03 392 both.
- DrawCur: of about 27 further forms only `(float)laysize.y` in either spelling; locals, split statements and reorderings leave 3 to 8. The strongest of the five.
- cameraMain: also `(float)( 970 - tcam.dist )` and `970.0f - (float)tcam.dist`; every form without a cast leaves 2 to 9. It stands after two lines of
  `(short)( ... )`. Vol. 1: 27 with the cast, 40 without.
- animEnemy: also `int ofs = 0; strcpy( anmName1 + ofs, ... )`, and an assignment to a `char *` local in the argument (record not checked). Helpers,
  `&anmName1[0]`, `+ 0` and casts of the source leave 1.

## STATEMENT ccEventFlagSet, eventSub: the statement was added after Vol. 1
- Line tables. American and Vol. 3: `if` 8899, a free line, `break` 8901, `while` 8904; Vol. 1: `if` 8212, `while` 8216: one line less inside the block, and its
  `if` leaves by `beq` straight to the end, which is what a plain `break` gives. Behind the loop the American version has 5 lines more than Vol. 1 (eventSub: 7) and no
  code for them; the start of the loop is on two lines (8896 `ev = 0`, 8897 the jump) where Vol. 1 has one. eventSub shows the same four signs.
- So our body without the statement is right for Vol. 1 (3 words left, all of them where the constant 50 is loaded), with it for the American one.
- Exact here: a value for ev or tbl. Ruled out: a flag local of its own (exact, but it leaves a record retail lacks: `census`), a dead store to eot, `0;`, `if ( 0 )`,
  `return`, `continue`, `goto`, `else while`, nine statements behind the loop without one in the block. `ccASSERT( 1 )` is exact but worse against Vol. 1.
- Reading (not proven): `ev` was given an end value and tested behind the loop, by a block whose content (a debug print?) is compiled out.
- The early `li a1,50` of Vol. 1: ten forms (constant locals, `static const`, enum, helpers) leave it unchanged with the older compiler. Open; retail's words are right.

## STATEMENT MainAcces_control, MainAudio_control, _GetLeafIndex: a test or a dead store on one line
- Line tables of all three discs leave room for one line between the label and the `break` (acces 52, audio 140, boss03 2180), Vol. 1 included.
- acces: 26 forms. Exact in both compilers: any test of a member whose branch is a `break`, or a block with an unread local (which the debug info would list).
  Not exact: an empty `if`, bare reads, self-assignment, `do { } while ( 0 )`, an empty `switch`, `ccASSERT( 1 )`, two separate cases, `return`. No local is recorded there, so it was a test.
  `if ( Accesmode == 2 )` is the plainest, and MainWebNews has the same in the same place (`case 3: if ( Webmode == 3 )`), by the same author, who writes one-line ifs.
- audio: `m = 0;` is exact as well, since the function has a local m; empty `if` 2, plain 2, `ccASSERT( 1 )` 2.
- boss03: `len = 0`, `c = 0`, `name = 0` and a test with a `break` are exact in both compilers. `index = index`, a dropped member read, `index = 0`, `ccASSERT( 1 )` aren't.
  The other cases all set `index`, so a commented-out or empty line isn't what stood here. Which local isn't decidable.

## STATEMENT SimplePlayStream
- `ccASSERT( 1 )` in its place 10 unpaired, in addition to it 3 (it ends the sharing of `lui 0x8000`), `ccASSERT( ccs )` 4, `while ( ccs )` 2, a guarded SetParam 3. No plainer form.
- Vol. 1 decides nothing: the 22 words are the clear colour's (an older-compiler difference in ccSetBGColor's sum, gone with a `volatile` asm in the function: then 3).

## STATEMENT SetCenter: improved
- `a2` for `a0` is the helpers' register record (the unit's row); with it our body fits Vol. 1 wholly, so nothing is left to explain there.
- Exact: any use of field->mx and field->my after both stores. Now `addx = x - field->mx * 600.0f` instead of `addx = field->mx`: the locals are floats, and GetHeight
  (same class, same two divisions) goes on to take exactly this remainder. Not exact: any value without mx and my, either before the stores, differences of ofs_x.

## STATEMENT MakeHill and DrawMiniMap: the given explanation (an asm in a dead branch) is refuted by Vol. 1
- Vol. 1's MakeHill has `80 - size` in one register for both calls and the two cells in s7 and s8. The older compiler does neither in a function with an asm
  (six forms of dead asm tried, 89 words from Vol. 1 each). Without one it does both. DrawMiniMap on Vol. 1 likewise keeps `&xpos[1]` and `&ypos[1]`, which an asm ends there.
  FIELD::Hide and SetObjectPosition2, which do have a `ccASSERT`, fit Vol. 1 with 0 words, so the older compiler is a fair judge.
- shape-30's claim that only an asm ends the sharing is wrong: an assignment to x that is later folded away does it too. `x++; x--; y++; y--;` in the loop is exact in MakeHill
  and 18 words from Vol. 1 instead of 89; in DrawMiniMap the same leaves 4 words (120 from Vol. 1, against 122).
- MakeHill has a form without any codeless statement, without the invented CheckHill and without the unrecorded array `cell`, exact, 18 from Vol. 1:
  `if ( field->CheckMount( CX, CY, CX + Half( size ), CY + Half( size ) ) )`, `SetHeight( i + (int)x / 2 * 2, j + (int)y / 2 * 2, ... )`, `mnt[i / 2 + CX][j / 2 + CY] = 1`, where
  CX is `x / 2 * 2 / 2`, CY the same of y and Half an inline returning `n / 2` (without Half: 2 words). The kept expressions explain why neither disc records the cells.
  It rests on a cast to the same type instead: a PROVISIONAL-CAST case, so the choice is the user's. I think it the better one.
- Not exact: helpers that step their parameter (they merge x with it), about 30 other forms. For DrawMiniMap no form without a statement was found (casts 82, stepping helpers 21).
- Open: the 18 words are a rotation of this, size and the first cell on Vol. 1. What the real statement was.

## STATEMENT ccSelectTarget: replaced, the statement is known
- It is `cset = 1;`. Vol. 1 has `li a0,1` on a line of its own in that arm (926, +180); the newer compiler drops the store because the register still holds 1.
- fn's record in v0 comes from `fn = game->GetField(); if ( fn > 0 && fn < 13 )`: retail's lines 1011 (the load) and 1012 (the two tests) ask for the split.
- With both, ci1, ci2 and cset were in other registers (124 words), until `cia` was only the masked value: `if ( ( cia = cmnd->GetType() & 0x0700000f ) )`, GetType() again at the later
  tests. Exact, 0 of 19 records elsewhere, no `S` row. `cia = ...; if ( cia )` is exact too but leaves cia's record wrong.
- Method worth using elsewhere: a store the newer compiler drops as redundant is still there in Vol. 1's code.

## STATEMENT ccBossEffRockTower::Draw: replaced, the statement is known
- Vol. 1 records reserveSE1 in s3 and uses it: `reserveSE1 = 0;` before the loop (5669), `reserveSE1 = 1;` in this block (5709), `if ( reserveSE1 ) ccSeOn3DNote( 56, ..., 72 )` behind it (5735).
  The American version lost that use (its lines 6957 to 6978 are free) and plays another sound; the two stores then leave no code. Its free line 6891 is where `reserveSE1 = 0;` stands.
- `if ( tblNum & 1 )` is the `andi` on line 6932. cnt is something else: Vol. 1 has no such test but records cnt in v1 as well. `cnt = m_actCount++;` gives v1 and matches; three
  sisters of the unit have `count = m_actCount++;`. `while ( ( cnt = tblNum-- ) )` gives v1 too; `cnt = 0` and a copy of interval don't.
- No exception is left: 0 words, 0 of 10 records elsewhere.

## STATEMENT NextProccess
- Vol. 1 has the same block without code (its 16 + 16 words are cases the American version added). Lines 1081 to 1083 are free, where the sister cases set result and proccess.
- Only a value for sel is exact, 0 or 1 alike. Not exact: self-assignments of result, proccess or sel, reads, `|= 0`, `return`, `break`, an empty statement, `ccASSERT( 1 )`.

## STATEMENT ccBoss06::ccBoss06: the self-assignment is refuted by Vol. 1
- Both discs load `this` alone on a line (458; Vol. 1: 286) and store the table through that register four lines later (462; 290). With the older compiler a member assigned to itself, a dead
  read or a struct copy leaves no such load: 98 words from Vol. 1, as with no statement at all.
- What gives the load first in both compilers (exact, 95 from Vol. 1) is an address or object formed before the value: `Ref( this ) = BOSS06AnmTbl` with an inline returning a reference, a
  setter with a pointer local, `ccBoss06 *bs = this; bs->actAnmTbl = ...`. A named local would be recorded (it isn't), and one call puts load and store on one line (`lines`), so two statements.
- Not exact: setters that store directly, `*( &actAnmTbl )`, `( *this ).`, casts, `?:`, a value from an inline. The seven sister constructors have the plain store.
- Kept as it is: each exact form is as much a guess. Not known: what formed the pointer on line 458.

## STATEMENT ccFallElement::ccFallElement
- Exact: `drad = 2.0f * PI / m_elmNum;`, the same with its constants in another order, `drad = m_elmNum`. A plain `0.0f` leaves 3 words, the statement behind `rad = 0.0f` 1.
- So a value that depends on m_elmNum is needed; the name and the sister case's `rad += 2.0f * PI / m_elmNum` give this one. Vol. 1 is 6 words off with every form: not decided there.

## STATEMENT BOOK::Disp04, the SP test
- `if ( sp > 9999 )` is one word on a line of its own on all three discs, and nothing between it and the itoa line. An empty block or `ccASSERT( 1 )` doesn't keep it. The value set and its variable are open.

## UNIT-DECLARATION hdSynPortVol: confirmed
- `dwarf1 var` on all three discs: `unsigned short [4]` in sndlib.cpp and sndSYS.CPP, `unsigned int hdSynPortVol[]` in NameEntry.cpp. The declaration is recorded, not guessed.

## LOCAL-ALIGNMENT
- A scan of every recorded local of the American disc: of all arrays of 16 bytes or more on the stack only `ccsName` of initEntryCCS (sp+232) isn't at a multiple of 16.
- Probes: char[30] as typedef, struct, union, signed char, with an initializer, in an inner block, volatile, [2][30]: all at multiples of 16. So an alignment was written; where (name, typedef) no disc tells.

## R18: the asm helpers, read against Vol. 1
Method: every unit compiled by the older compiler (2.4-001213) with a helper as it is and with a C form of it; each function that changes, against Vol. 1's code.
- **ccASSERT** (its nop dropped): 63 functions change, only 5 come nearer, by up to 6 words; MakeFloor 206 to 640, SetAnm 329 to 604, MakeRoom 369 to 595, SetObjectPosition2 0 to 13. So the asm is on Vol. 1 as well.
- **ccVu0ZeroVector as `*(u_long128 *)v = 0`**: 40 of 43 functions come nearer, eight to 0 (effCure, effSanity, effResurrect, effAbilityUp, effMagicAttackSign, effOpenTrapBox, ccHitMarkDisp,
  CheckBeaconPos). **ccVu0ClearVector as the same store**: 62 of 104 nearer, though its instruction is then the wrong one (IceAttack 78 to 16, Pattern07 121 to 47, ccDog::effect 25 to 1).
- `sqc2 $vf0` exists only as asm. So on Vol. 1 an asm helper with an operand did *not* end the sharing of expressions, and in the American build the same helper does. ZeroVector changed between the two
  in exactly the same way, so it is the same kind of helper. In our compiler only a `volatile` asm behaves like that (a plain one, or any C store, volatile included, leaves 5 words in CheckBeaconPos, 43
  in ccParticleNoDamage, 114 in SetLightMatrix).
- Most plausible, not proven: `__volatile__` was added, or the compiler of Vol. 1 is a build between ours that lets a plain asm pass. With 2.4-001213 every form of asm with an operand ends sharing (operands
  by name, `asm { }`, inline functions, a precompiled header; an `asm` function doesn't, but takes a0). Also open: that ZeroVector was a C store in Vol. 1.
- **For the tools:** a `Vol. 1: N` count of a function that uses ccVu0ZeroVector or ccVu0ClearVector is too high. Take the C store for that comparison.
- **What this does to MakeHill and DrawMiniMap:** `ccASSERT` ends sharing on Vol. 1, so an assertion there stays refuted. An asm with an operand is not refuted by Vol. 1.
- The sign extension in ccVu0FtoI12Int and ccVu0FtoI0Int written as a C cast of a long or a quadword instead: MoveTexture 4 words (Vol. 1: 7 for 3), TOBJ::Move 4 (116 for 112), SetNoize 2 and more. It belongs in the asm.
- The helpers of libcc3d.h, shadow.h, sysview.h: all read. Each holds COP2 or MMI instructions, which the compiler emits only from assembly; whether one asm held several of these operations isn't recorded.

## GOTO Func_str9000
- Vol. 3 is the same to the word, Vol. 1 is another version without BossSkillName: no second witness.
- 27 forms without a label into the block (`&&`, `||`, nested, early returns, a loop, `?:`, a flag, a switch, a predicate inline in four forms, a getter): 5 unpaired at best. A label behind both
  tests doesn't fit either (5), so what is needed is the block first and two jumps back to it. The `goto` is a form that has this property; nothing shows that it was the original's.

## UNINIT-TABLE and HELPER-REGS
- **Needed:** with the uninit tables empty exactly the 180 functions differ, with helper-regs empty exactly the 46. No row is idle.
- **Helper record, proof:** our source built without the record is Vol. 3's code to the word for CalcBattleDamage, DrawHeightOnMiniMap, DrawKeyObjectOnMiniMap, DrawSubObjectOnMiniMap, DrawMesh, GetHeight,
  SetCenter, SetMagicCircle, EigenVector and ccView::SetFrame (2 to 171 words off with it); 22 others are Vol. 3's code with it. Of the remaining 14, 9 are nearer with it, 4 without, 1 equal: versions that differ.
- **Uninitialized byte, proof:** one more flagged constant (10; in moveECS 8), nothing else changed, gives Vol. 3's code for moveEC, moveECS, moveED, moveEDD and moveEL.
- **Test for a hidden source cause** (disasm of every game function, all three discs): per called function and set of constants, the orders over all sites. An accident varies, a source form doesn't. actFollow, ccSetDist,
  SetFrame, SetFog, SetReflex, EntryFade, EntryFlash with a 448-high area, SpdDown( 0, 5 ): 2 to 7 orders each for one set of constants, 25 to 49% of the sites changed on Vol. 1. Accident.
  Only constants loaded as arguments are covered; constants inside expressions aren't.
- **What the test found: the full-screen fades.** All 113 EntryFlash calls over 512 by 384 have one order; EntryFlash2 (4) and EntryFlash3 (14) have one each, and those two change at every site on the Japanese discs.
  So there is one parsed expression, not one per call: default arguments. `ccScFade`'s four entry functions have them now; ccEntryScreenFlash, ccEntryScreenFlash3, SCREEN_WIDTH and SCREEN_HEIGHT, all invented, are
  gone. Checked under the unpatched compiler: with literals the byte differs from site to site (0, 0x6d, 0x78, 0x25), with the defaults it is the same at every site of a unit. The rows stay: the byte is still an accident.
  A helper with x, y and w in locals makes 26 of these functions exact without a row, but it is refuted: seven others don't follow, and neither does the change between the discs.
- **DispSelectCursol** (16 functions) looked like a source cause too: nearly the same on all three discs. But the unpatched compiler gives retail's order from our source in 11 of the 16, and in RecordMenuDisp and GtNewMenuDisp the
  other one: the byte is memory the same function freed just before, so it repeats. Accident.
- Found on the way: n0 and n1 of the four option menus (Vibration, DataDrainDemo, Voice, Strwin) hold the window's place, then the text's (two free lines before SetPos, two before SetClm, the idiom of SoundMenuDisp).
- **Lead:** 186 other places in src say that nothing reads a recorded local. The line table's free lines can tell what they held.
- METEO_T's constructor and destructor and ccDrawElement's destructor have no records in retail: the compiler's own, no longer declared.

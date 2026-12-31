# Rulings that let a function count

`AGENTS.md` ("Code-rules profile") has a line for each; this is the full text: conditions, evidence, how to revoke. Only the user relaxes a [match] rule or adds a
function to a provisional ruling; taking one out, because the original's source was found, is always fine. A marker in the source for a
function that isn't in the ruling's list (`tools/src/rules.c`) is a [match] finding.

Every provisional ruling is reviewed before the project is called complete, and whenever a new lead fits it: the goal is the original source,
not only its bytes. To revoke one: set its switch in `tools/src/rules.c` to 0. Its functions then become `MATCH-PENDING`, bytes unchanged; park them.

## UNINIT-TABLE ruling

A function whose only difference from retail is the float-load order the uninitialized byte decides counts once its `uninit` set is a row
of its unit's table, `config/uninit/<unit>.tsv` (Toolchain). The row restores a value retail's build had by accident; the source stays
ordinary. A row is evidence, like a park note: only the set `uninit` found for a body whose source is otherwise right. A lane writes its
own unit's rows (`uninit -w`); the orchestrator reviews them at merge like any source. `report` prints how many matches rest on the tables.
A function that matches with the byte cleared needs no row

**The other games** (the user, 2026-12-31): the ruling covers them on the same terms. A game's own rows are in `config/<game>/uninit/`, written
by `uninit -g GAME -w`. Infection's rows hold there too, as the compiler ran over nearly the same units; an own row replaces Infection's, and
`-` clears it where Infection's is wrong for that game. An own row is kept only when the function matches with it and not without it. Only
Mutation has a table: Outbreak and Quarantine were built by a later compiler that `mwpatch` can't patch, so nothing rests on the ruling there

## HELPER-REGS ruling

A function whose only difference from retail is the helpers' register record (Toolchain) counts once its unit is in
`config/helper-regs.tsv`, with a row naming the function. A unit goes in only when setting the record makes a function exact or removes
most of its difference, breaks none, and no retail function earlier in the unit sets it. The source stays ordinary. The orchestrator owns
the table; a lane reports a unit that needs it. `report` prints how many matches rest on it

**The other games** (the user, 2026-12-31): the ruling covers them on the same terms, with Infection's units and those of
`config/<game>/helper-regs.tsv`, which `helperregs -g GAME` checks. Only Mutation has a table, for the reason above

## UNIT-DECLARATION ruling

The user's exception to R2: a `.cpp` may declare a global itself, instead of including the header that declares it, only where retail's
debug info records another declaration of it for that unit than the header's (`dwarf1 var` prints each unit's own where it differs) and the
bytes need it. It is written as that unit recorded it, with `// RULE-EXCEPTION: R2, UNIT-DECLARATION: <global>.` and the evidence at most
four lines above. `rules` lists these as advisories, and any other `extern` in a `.cpp` stays an R2 [match] finding; whether the evidence
is real is checked at review. Now: `hdSynPortVol` in `NameEntry.cpp`

## PROVISIONAL-VOLATILE ruling

**Provisional, may be revoked; must be reviewed again.** A local `volatile short` counts only where it holds a 16-bit angle between a float
conversion and its use, in a function of a `.cpp`, with `// RULE-EXCEPTION: R17, PROVISIONAL-VOLATILE: <functions>` within ten lines above
it (one marker for each such local, naming every function whose match rests on it, callers of an inline helper included). Now: `RAD2DEG`,
`DEG2RAD`, `ccAnmCtrlRot_SetCtrl`, `CLOUD::SetPos`, `CLOUD::Move`. Evidence: retail stores the short to its own stack slot and reloads it
at once (`sh`/`lh`), in four units; its debug info puts the two recorded ones on the stack. The word has a reason: with a plain short this
compiler drops the wrap to 16 bits that the angle sums rely on (probe). Vol. 2's code agrees by the older compiler: exact for `RAD2DEG`,
`DEG2RAD` and `CLOUD::SetPos`, one word off for `CLOUD::Move` (the compiler's own), and 4 to 30 words worse with a plain short. It isn't
proven: a pointer to the local, copied in an inline helper, is exact too, and MW leaves `volatile` out of the debug info; `volatile` is the
one plain form that fits all five. A new function needs the orchestrator's review before it joins the list; `volatile` anywhere else stays
an R17 [match] finding. **Review:** the user wants this looked at again later, against the project's goal (the original source, not only
its bytes) and the other rules, R17 first: do it at the latest before the project is called complete, and as soon as another cause of the
round trip turns up (then the source changes and the ruling ends). `rules` lists the functions as advisories and `report` counts them. To
revoke: set `PROVISIONAL_VOLATILE` to 0 in `tools/src/rules.c`; they become `MATCH-PENDING`, with source and bytes unchanged

## PROVISIONAL-STATEMENT ruling

**Provisional, may be revoked; to be revisited for the original source.** The user's exception to R17 (2026-12-30): a function counts
although one statement in it is a guess, when retail proves that a statement stood there (a branch or jump kept for an empty block, a
source line without code, a recorded local nothing reads, a local the registers show in use after its last visible use) but not which one.
Conditions: everything else is byte-exact and passes the rules; the statement is an ordinary one that fits its place, the plainest of the
exact forms, never an invented no-op helper, extra parameter or cast; `// RULE-EXCEPTION: R17, PROVISIONAL-STATEMENT: <function>` with the
evidence sits right above it, saying that the wording isn't known. Now: `Acces_control::MainAcces_control`,
`Audio_control::MainAudio_control`, `Audio_control::SimplePlayStream`, `ccBoss03::_GetLeafIndex`, the `ccBoss06` constructor, the
`ccFallElement` constructor, `eventSub`, `ccEventFlagSet`, `ccSaveSys::NextProccess`, `WORLD::SetCenter`, `WORLD::DrawMiniMap` (three
statements, all needed: the user's decision, 2026-12-30). For the last one the proof is that repeated sums are worked out again. `ccASSERT( 1 )`
stands for what caused it, but was not the original: Vol. 1's code rules an assertion out there. `BOOK::Disp04` too (the body of its
SP test, on the line of the `if`; the same day). `ccLattice::MakePacket` (2026-12-31): the depth limit assigned to `ptr` inside a test that
is always false; Vol. 1's compiler needs that form too, and no other local, constant or helper gives it. `ccAISystem::SendMessage`
(2026-12-31): a test of the sender whose block left no code; the load it left behind has no line of its own, and Vol. 1 lacks it and four
source lines there. Read on Vol. 2 (June 2002): it has the statement of `eventSub` and `ccEventFlagSet` too, and lacks `SendMessage`'s
test, as Vol. 1 does, while Vol. 3 has it; `DrawMiniMap`'s repeated sums are on all of Vol. 1, 2 and ours, and an inline helper for them
gives 45 words or more. Two former cases show how such a statement is found: `cset = 1;` in `ccSelectTarget` and `reserveSE1 = 1;` in
`ccBossEffRockTower::Draw` still have their code in Vol. 1. The list is in `tools/src/rules.c`: a marker for any other function is a
[match] finding, and only the user adds one. A cast or a value that merely moves a load or a register is not such a statement. **Review:**
each new lead about statements without code is tried on these, and the list is gone through again before the project is called complete;
when the original statement turns up, the marker and the list entry go. `rules` lists them as advisories and `report` counts them. To
revoke: set `PROVISIONAL_STATEMENT` to 0 in `tools/src/rules.c`, and park them again

## PROVISIONAL-NOINLINE ruling

**Provisional, may be revoked; to be revisited for the original source.** The user's exception to R17 (2026-12-30): `#pragma dont_inline on
... reset` counts around `ccDLSortNode::StoreDLNode`, and nothing else, marked `// RULE-EXCEPTION: R17, PROVISIONAL-NOINLINE: <function>`.
Evidence: the compiler expands the function's recursion, here and in `AddAll`, unless inlining is off for it; its limits (15 statements, 1
KB of locals, no class by value) don't apply; no disc expands it. It was not `auto_inline off`: that would expand `AddPacketBack`, whose
body is in the engine headers. Not known: how far the pragma reached. To revoke: `PROVISIONAL_NOINLINE` in `tools/src/rules.c`, and park it
again

## PROVISIONAL-GOTO ruling

**Provisional, may be revoked; to be revisited for the original source.** The user's exception (2026-12-30): `Func_str9000` counts with a
`goto` back into a shared block in the `BossSkillName` constructor, marked `// RULE-EXCEPTION: R17, PROVISIONAL-GOTO: <function>`.
Evidence: retail has the block once, with two later tests that jump back to it; about 30 forms without a label leave 4 to 14 words. It is
the weakest of these cases: another form may exist. To revoke: `PROVISIONAL_GOTO`, and park it again

## PROVISIONAL-CAST ruling

**Provisional, may be revoked; to be revisited for the original source.** The user's exception to R17 (2026-12-30): a cast to the type a
value already has counts in `cameraMain` (`cameraPosCalc` with it), `ccEnemy::animEnemy`, `SaveData_control::DrawCur`, `BOOK::Disp03`,
`BOOK::Disp04` and `WORLD::MakeHill`, marked `// RULE-EXCEPTION: R17, PROVISIONAL-CAST: <function>`. Evidence: retail's order or registers
show the node only a conversion makes; for the first three a written cast is the only maker found, for the two pages an implicit conversion
to `unsigned int` does it as well; in `MakeHill` the cast took the place of a guessed statement, an invented helper and an unrecorded
array, and brings our code from 89 to 18 words from Vol. 1's. `mwBload` and `ccDecodeMpeg` joined on 2026-12-31: two files, one C and one
C++, store through the address they then pass, which only a pointer conversion gives. Both are exact on Vol. 2 with the cast, by the older
compiler, and 2 words off without it. Only the user adds one. To revoke: `PROVISIONAL_CAST` in `tools/src/rules.c`, and park them again

## LOCAL-ALIGNMENT ruling

The user's ruling (2026-12-30): an `aligned` attribute below 16 on a local array counts where the discs' frames show that alignment and the
compiler gives it no other way, marked `// RULE-EXCEPTION: R17, LOCAL-ALIGNMENT: <evidence>` at most six lines above. Now: the name buffers
of `ccEntryCtrl::initEntryCCS` and `ccThDrainEnemy`. Whether the original wrote it on each name or in a typedef isn't known. `rules`
rejects an unmarked one; a new one needs the orchestrator's review

## R18 ruling

**The user's R18 as written (`decomp-code-rules`): assembly is not source, with two exceptions.** (1) *Original helpers*: an inline-asm
helper the evidence shows the original had is allowed inside otherwise-C functions; those functions are listed and counted. Nothing limits
it to an instruction class (the VU0 set, `sq $zero`, `ccASSERT`'s nop are all such helpers); what counts is the evidence. Here a helper
counts when: it is a macro in a module header under `include/`, one per operation (look for an existing one first), operands passed through
constraints; a `// RULE-EXCEPTION: R18, ...` comment block sits right above the `#define`, giving the retail evidence (the instruction, how
many sites and functions carry it, the probe showing no C spelling reproduces it, why a `volatile` is there if it is) and the invented name
marked. `rules` checks the location, the marker and that the template holds real instructions, and lists users as R18 advisories; whether
the evidence is real is the reviewer's call at merge. (2) *Original assembly*: a function the evidence shows was written in assembly
(`functable` gives an assembly unit's functions, and the ones `config/original-asm.tsv` lists, kind `asm`; `crt0.s` has none) is
`ORIGINAL-ASM`: listed, counted neither way. **Never:** assembly in a function body or a `.cpp`, or assembly used to steer registers, order
or branches or to get past a wall (no retail evidence of the helper): park the function. If a C spelling of a helper turns up, the macro
changes and every user follows. *VU0 macro-mode functions* (`_SetLWMatrix`, `_ccCheckBoundingBoxEx`, and any like them: `vmula`/`vmadd`,
`vcallmsr`, `ctc2`/`cfc2`, `bc2t` polling inside an otherwise-C function): MWCC has no C spelling for these instructions, so the original
necessarily had inline assembly there, and exception (1) applies. Each helper is one operation the reader can name (load a matrix into VF
registers, multiply by it, start a microprogram, wait for VU0), shared with every function that does the same; a macro that holds a whole
function body, or one that exists only to fix a register or an order, is assembly in disguise: park the function

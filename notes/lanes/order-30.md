# lane order-30: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## The compiler mechanism: why a same-type cast changes the order
Seen in the disassembly/decompilation of `mwccps2.exe` and in the expression trees read under gdb (breakpoints at 0x4ba1e3 and 0x4ba2b6,
the statement in ebx, its expression at +0xa; node: +0 op, +1 cost, +4 result unused, +5 "contains a call", +0xa type, +0x18/+0x1c operands):
- An explicit cast to the type a value already has keeps its node (op 0x30, built at 0x4ef8a0; pointers 0x46b820). Nothing folds it.
- The code generator of op 0x30 (0x4a0660) puts its operand into a register **at once** (0x499660). A member, array or address without
  the cast is a lazy operand: its load or `addiu` comes out only when something uses it.
- A float binary operation (0x4a2a00) generates both operands (0x49b2d0) and only then loads the lazy ones, the left before the right.
  So a plain member on the left loads *after* everything the right operand computes, whatever the costs.
- 0x49b2d0 takes the right operand first only when its cost is more than 2 above the left's (leaf 0, load +1, constant 1,
  +, -, comparison: sum + 1, * and /: sum + 2, cast + 1, call 10 + arguments).
- A call (0x4a4960) first generates the arguments whose "contains a call" byte is set (a float conversion sets it), then the rest in order,
  and only then moves lazy ones into their registers.
- The optimizer makes such nodes too (flag 0x80): a use of a local or a helper's parameter, replaced by the temporary
  that holds its value. That node reads a register, so what loads early there is the temporary's own assignment.
- The arguments of an inline helper are assigned last to first, each a statement of its own.

## ccBoss06::ccBoss06: MATCH-PENDING, exact, helper stand-in gone; a statement is proven, its wording isn't
- `lines`: retail's `lw v1,28(sp)` (this) is alone on source line 458; the table's address and store are on line 462, the call before on 457.
  So there are two statements, and no accessor (`ccActAnmTbl`, removed). No sibling boss constructor has that line.
- A member assigned to itself leaves exactly the load of `this` (the store and the member's load go, the base stays and is reused by the
  next statement): `actAnmTbl = actAnmTbl;`, `cheatHP = cheatHP;`, `param = param;` all MATCH, with retail's line split.
- Ruled out by `variants`: a read, an empty `if`, `+= 0`, `*= 1`, `|= 0`, `&= -1`, `<<= 0`, `/= 1` (4 words, no trace); `= 0` or the table stored
  twice (256: not eliminated); a float member or `base->width` assigned to itself (stays).
- This is the PROVISIONAL-STATEMENT case; only the user can add the function.

## mwBload, ccDecodeMpeg: still MATCH-PENDING (the user's ruling stands)
- Mechanism: `argp[0]` stores sp-relative; the cast's node puts `argp`'s address into a register after the value (`li v0,16`, `addiu a2`), and the call reuses it.
- mwBload's recorded `void *pBuffer` (v0): `pBuffer = argp; *(unsigned char *)pBuffer = 16;` would make the cast real and does record v0, but the
  address then comes out before the 16 (2 words, `variants`), so it isn't that. `pBuffer = pAddress` (read by sceRead or not read) records v0 as well, without
  changing a byte, with the cast still needed: a guess, not put into the source.
- Any other pointer conversion is exact too (a struct laid over argp, a helper with `void *`); the bytes can't tell which. Both functions hold the same
  two lines, so one snippet was pasted into both.

## ccEnergyGrowElement::ccEnergyGrowElement: MATCH, with an index helper
- `static inline int ccEnergyClutNo( int type ) { return type - 134; }` in effect2.h, `cltStr = c[ccEnergyClutNo( type )];`. Every record agrees.
- Why: MW folds the constant of a plain `c[type - 134]` into the table's address in the frontend, before inlining. Retail has the difference as
  a value of its own, at both sites of the table (here and ccBossEffEnergyGrow, bosseff.cpp): the helper is exact at both, the plain
  subscript at neither (`variants`). The old note's "index helpers (folded)" doesn't hold for a helper that returns the index.
- For the orchestrator: ccBossEffEnergyGrow now has `type -= 134; cltStr = c[type];`, exact too; the helper should replace it (tested: MATCH).
- Also exact: the helper with a local (`int n = type - 134; return n;`).

## kyviaGomora::Move: MATCH, a structure assignment
- `*(ccVector4 *)bodyHit.pos = *(ccVector4 *)hitVec;` with `struct ccVector4 { float v[4]; };` (invented name, unit-private). The stand-in helper is gone.
- Four `lwc1` from one base register, then four `swc1`, is how MW assigns a structure with a `float[4]` member. Proof in a function with recorded types:
  ccBossAfterImageEx::Init (boss.cpp), whose 30 words on source line 1295 are exactly `m_eai = *eai;` (`variants`: MATCH); it has the pattern twice.
- The earlier trial used `{ float x, y, z, w; }`, which stores after each load (6 unpaired), and dropped the idea because no such type is recorded. MW
  records only the types of variables and members, not one that only a cast names (probe: `VEC4` in a cast is missing, `USED u;` is there).
- For the orchestrator: boss.cpp's `ccCopyVector4` and the nine member copies in ccBossAfterImageEx::Init should become `m_eai = *eai;`, and the helper go.

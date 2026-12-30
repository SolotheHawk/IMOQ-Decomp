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

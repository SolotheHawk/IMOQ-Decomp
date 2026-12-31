# Compiler notes: what a difference points to

What CodeWarrior PS2 3.0.1 (020123) does with a spelling, found while matching .hack//Infection. Read this when a function differs and
`AGENTS.md`'s table "Which tool, when" has been gone through; look the sign up below, then read that section only. Each note names the
function it was found on. "Probe", "lead" and "reading" mean that it isn't proven beyond that. A new finding goes into its section here,
once, with its evidence; `AGENTS.md` gets a line only when every session needs it.

| what differs | section |
|---|---|
| calls: one side expands or calls a function the other doesn't; every small thing in a unit is off | Units, headers and inlining |
| an argument, a global or a member loads too early or too late; a local recorded in `v0`; the same shift at several call sites | Helpers and accessors |
| the same instructions in the same order, other registers | Registers |
| the same instructions in another order; a value worked out again, or kept; `c.eq.s`, `slti`, extensions | Expressions and evaluation order |
| branches, blocks, `nop`s; retail's lines (`lines`) are grouped another way than ours | Statements and blocks |
| the frame's size or slots; a recorded local nothing reads; two locals swapped | Locals and the debug info |
| only float constants load in another order; `a2` where ours has `a0` near a float-to-int conversion | Compiler state |

Before trying spellings, order matters: referents first, then calls, control flow, frame, and registers or schedule last.

## Units, headers and inlining

- **What `-inline auto` expands** (read from the compiler, `0x4660c0`): a function defined earlier in the unit, with at
  most **15 statements** (an implicit return may count; labels and empty statements don't) and at most 1 KB of locals. So
  when retail calls a small earlier function and ours expands it, the original spelling had more statements: two
  assignments where ours has one with a comma (`ccHeapFree::SearchFree`), and the reverse when retail expands and ours
  calls. A function defined after its caller is never expanded: check the order of the definitions against retail's
  addresses first (`ccView::SetFrame`). Never use `#pragma auto_inline` or `dont_inline` to settle it: `MATCH-PENDING` (one exception: PROVISIONAL-NOINLINE ruling).
- **A wrong inline level can leave a wall of one register or one instruction, with every call expanded as in retail:** `SetSmallMESH` was
  exact at `level=3`, where `level=2` shared one argument with a kept expression. On a wall with inlines two deep, try the next levels up (`flags`)
  first; what a note ruled out at the wrong level says nothing.
- Rows marked `default` aren't confirmed, and a row whose only evidence is `delay 0/N` tells `-O2` from `-O4,p` and
  nothing more: it says nothing of `,p` or `-inline`. Most units with no source yet are in that state. Settle the
  flags with the unit's first bodies: `flags UNIT` compares the sets, `flags -w` records the choice with its
  evidence. Run it again on a unit whose walls differ in calls or size: a wrong set looks like a wall. `-O2` and
  `-O1` have matched the same probes so far; `-opt noschedule` is not an option.
- A global every retail access reaches absolutely (`lui`/`lw`), never gp-relative, is declared
  `__attribute__( ( section( ".data" ) ) )` (`volumeNum` in `mcard.h`).
- `-g` doesn't change code; it gives every function its own section, as in retail.
- **The engine headers were precompiled**, at the game's `-O2,p`: `include/system/engine.pch` lists them, the Makefile builds `build/mwcc/engine.mch`
  from it and puts it before every C++ unit. The compiler keeps the settings an inline body was parsed with, so retail's merged copies of their
  functions are unscheduled in the `-O4,p` units too, and a precompiled body leaves no debug or line record: retail has neither for any of them, while
  copies from the game's headers have both. `~ccMorpher`, scheduled, is the compiler's own destructor. So an inline body in an engine header is written plainly,
  in its class; a pragma there is wrong. Which headers were in it, and their order, isn't recorded (`libccs2.h` changes `Decode_Layer`, so it isn't here).
  A header `variants` changes is precompiled again for that variant; the older compiler can't read ours and takes the headers as text.
- **Compile units: four of them hold other `.cpp` files.** Retail's debug info has one compile unit for each group
  (`dwarf1 units`: a `unit` row, then the functions of every file in it), and `@N` literal numbers run on through
  the group, where a file of its own starts near `@700`:
  - `system/system.cpp` includes, in this order before its own code, sysmem, sysdebug, syshelper, syspad, sysframe,
    sysdl, sysblt, sysview, sysdrawenv, sysaxis, syslayer and syspcm;
  - `system/libcc3d.cpp` includes `shadow.cpp` after its own functions; `system/libccs.cpp` includes `anmctrl.cpp`
    before `MakeAnimeIndex`; `source/gamectrl.cpp` includes `uprollstr.cpp` after its own functions.
  
  The build does the same: the including file has the `#include "x.cpp"` lines, and `config/groups.tsv` lists each
  included file with the file that includes it. An included file has no object and no `config/flags.tsv` row of its own;
  every tool still takes its path (`match system/sysblt.cpp` builds `system.o` and lists that file's functions). Inside
  a group the compiler can expand any function defined earlier in it, and types, statics and `static inline` helpers are
  shared: one definition for the group. A lane that owns one file of a group owns the whole group.

## Helpers and accessors

- **An argument loaded early marks a missing inline helper.** When an argument's load comes out too late and
  nothing else differs, run `permute`: if its best state pre-loads that argument into a temporary the debug
  info doesn't record, the temporary is an inline helper's parameter (MW evaluates a helper's arguments before
  the object or global the helper then reaches). Restore the helper in its class's header, invented name
  marked: `ccLayer::AddActive( z, ... )` (lattice SendPacket), `ccStream::GetChunk( name )` (area01),
  `ccAnm::GetSubst( name )`, `ccDelLight`. Never keep the temporary itself. Where no helper explains it yet,
  the order also moves with compile context (the definition parsed just before a helper): park it
  `OPEN: ... (AGENTS.md, inline context)`.
- **A local retail records in `v0`, while the code keeps it in another register, was set straight from an inline call** (a
  float: recorded at `sp+` the frame's size). It holds in our build too, so it proves or rejects a proposed getter even when the
  word count doesn't move, or rises because a second one is still missing. `locals -v` lists every parked function that lacks
  such a call. A matched function can lack one too (exact, but not as the original was written): the same local in its sister
  functions confirms an accessor (`GetLinkRoot()`: four staff-roll functions). Nine menu functions closed on it (`ccGetCondition( cmnd )`, `GetBaseParam()`, `saveData->GetItemList( 0 )`).
- **Missing accessors can hide each other.** A right helper may break a function that lacks a second one: `ccSpadAlloc( sizeof( S ) )`
  (`system.h`), which every scratchpad frame is taken with, broke `ccSkillHold` until `tType` came from `GetType()`, and
  `ccSortCmnd` until the next entry came from a getter. So when a helper that is right elsewhere breaks a function, read its other
  `v0` records (`locals -m`) before dropping it.
- **Declaration order and accessors count together.** The original declares its locals in the reverse of the debug info's listing;
  `locals -o` shows where ours doesn't. Either one alone can show no gain, or look worse: `ccThBook` was exact with a wrong order and
  three raw reads, 36 words off with the accessors, and exact again, every record right, with the order too (`videoCallback` and
  `ccSelectTarget` likewise). So set the order first, then judge accessors by the records, not by the word count.
- **What an inline accessor changes besides:** a getter's load comes before a call in the same expression
  (`rand() % 100 + ccGetErosion( saveData ) / 2`); a global stored inside an inline (`ccSetActiveLayer( layer )`) isn't loaded
  again by the next read.
- **A parameter of an inline helper gets a higher register priority** than the caller's own variable. Where only the saved
  registers of parameters are rotated, look for a call that passes one of them through a helper the class would have
  (`CopyCharPos( v, ch )`, `ccEffect::SetOffset( p )`): that alone closed `effDrain` and two others.
- **How deep an accessor is counts.** A local set through a second inline level (`GetLayer()` reading `ccLayer::GetActive()`) ranks
  lower for the saved registers than one set through a single level: that alone closed `MakePacketStr` (481 words to 0) once its
  records agreed. Where the records agree and only saved registers rotate, try the accessor's own read through a second one.
- **A getter that keeps its value in a local isn't one that just returns the member:** the value gets a variable numbered with the inlines' temporaries, below the
  named locals (`ccGetCmndLink`: `ccDeleteCmnd`). Test the change of a shared getter on every user (`report -d`): there both forms are needed.
- **A helper that changes its own parameter in steps is worked out again at every call.** `x *= 2; x += ox;` in an inline gives
  the `sll` anew each time (`FIELD_MESH::SetHeight`); `x * 2` passed in, or `return n * u;`, is reused. Look here first where
  retail repeats a small sum.
  The parameter's type counts: with `short d`, `d -= 512; return d;` closed `evoActPon1`, where `int` left 3 words and an
  extension; `n &= ~1; return n;` closed `ccTransCode2Name`.
- **A constant in an inline helper's local loads before what it is added to**, at every use: `float y = 36.0f; return y +
  pos[i].y;`. Written out, `36.0f + pos[i].y` loads the constant first only at some of its uses, and a parameter doesn't do it.
  The town maps' `ccIconMapY` closed on this.
- **A constant kept in a register across a call** (`li s0,7` before `ccRand`, then the division by `s0`) can be a local of
  an inline helper, which isn't folded as a literal is (`ccKyviaRndSkill`).
- **`addu v0; move v1,v0` for a plain sum** is a helper that adds an offset argument, 0 here (`ccStrRight( x, s, ofs )`, `book.cpp`).
- **An enum-typed local of an inline function isn't folded** as an `int` or a literal is (`li` stays, `addu` for `addiu`).
- **A constant subtracted in a subscript is folded into the table's address,** `c[type - 134]`; retail keeping the difference as a value
  points to an index helper (`ccEnergyClutNo( type )`: `ccEnergyGrowElement`).
- **An address built in an ordinary register, not `at`,** is a value used several times: look for a helper with a pointer parameter
  where ours has a member function (`_setJumpData`: `OnThinkWave`).
- **An exact function can still be wrong where it is expanded.** `if ( f( x ) >= 0 )` and `m = f( x ); if ( m >= 0 )` were both exact
  in `ccRegisterEnemyOne`, but only the second in its caller. When an inlined body differs, check that function's own `lines` for
  `S` rows.
- **Shared `J` text at two sites, or a whole run of member stores on one retail line,** is a helper or the assignment of the whole structure (`currentOpen.phase = *eos;`).
- **The order in `strcpy( buf, p->name )` shows a lost `const`:** a plain `const char *` member forms the buffer's address first, a
  `char *` one loads the source first, and a copy helper's parameter does so for either (`ccFileList::name`). The debug info drops
  `const`. It holds for plain member loads; an array element's order doesn't change with it.
- **A string is made in the font with `ccMakeFontStr( "GP" )`** (`font.h`, invented name), in game units: its `const char *`
  parameter makes the string load before the global font, as retail has it at every such call with a literal. A direct
  `font->MakePacketStr( "GP", 0 )` loads the font first; it is right in the engine units (`sysdebug`, where the helper breaks three
  functions). `(char *)"GP"` in a direct call does the same as the helper: one `menu.cpp` loop (`BuyMenuDisp`) still needs that form.
  At another function's calls, a literal that loads too early or late points to such a helper.
- **Tags are cleared with the C store, vectors with the helper.** Tried at every site of the project: `*(u_long128 *)tag = 0` is
  right for nearly every DMA or GIF tag (the helper breaks those functions), and `ccVu0ZeroVector( v )` fits every 16-byte vector.
  So a vector cleared by hand, or member by member where retail has `sq $zero`, is the thing to change.
- **`*(u_long128 *)v = 0` written by hand is often a missing `ccVu0ZeroVector( v )`** (`system.h`): the bytes of the store are the
  same, but the helper's asm is `volatile`, so retail works addresses out again after it, keeps small arrays on the stack and
  leaves constants unfolded. Walls that closed on this alone: `ccNavi::CheckBeaconPos`, `cameraSetEyeLevel`.
- **A thread takes its function without a cast:** `thread.h` has an overload of `ccStartThread` for one that takes its `ccTscb`; the block it returns is then recorded as retail's (`ccStreamLoadPlay` keeps the
  explicit cast: retail loads the function's address first there). `SetDelete( func, data )` sets the thread's two delete members.
- **`GetChunk( name )`, never `GetChunkAdrsF( name, 0 )`:** the same code here, but Outbreak's compiler tells them apart: without the helper, eight functions of the boss, `gm*`, merchant and Grunty units stop matching there (tested).

## Registers

- **How saved registers are given out** (read from the compiler at `0x4a72e0`, `0x4aed10`, `0x4af040`, checked under gdb on two
  functions). Graph coloring: the variables are gone through by ascending internal number, each taken out once it has fewer than
  25 neighbours left, pass after pass; the last one taken out gets `s0`. Use counts matter only when none can be taken out. The
  numbers: `this` and the parameters first, then repeated expressions and the inlines' temporaries, then results of inlines with
  several returns, then named locals. A local set from an inline's result or a `?:` takes that temporary's number (the ones retail
  records in `v0`). So on a rotation:
  - put back accessors for raw member reads, all of them before judging: their temporaries leave first, which can move a named
    local without changing an instruction (`GateMenu` needed three together; any two left 51 words);
  - try an inline with a `return` per branch where ours has one `return` or a `?:` (`ccIsOn( still )`: `ccMenuCtrl::Disp`);
  - an accessor too many does as much harm: `Disp` reads `cmndt->base->type` itself.
  - `regs UNIT SYMBOL` replays this for a function and names the local to move, up or down, for retail's registers: start there.
- **What the recorded register of a local says** (1,130 of our own records agree with it): a local merged into a variable with a lower
  number leaves an empty one, which gets `v0`. So `v0`, with the code keeping the value elsewhere, means that retail set it straight
  from an inline's result, a `?:`, an expression the compiler keeps, or a parameter; a real register means a variable of its own,
  which was *not*. `regs` prints a hint for each local where ours is the other way round.
- **A repeated conversion that leaves no code gives a local the newest temporary's number** (`(int)x` or an `unsigned int` parameter; seen under
  gdb: the optimizer numbers repeated expressions last, in the order of their second use). So where a local recorded in `v0` ranks below a
  kept expression, look for such a conversion at both of its uses (`BOOK::Disp03`, `Disp04`). An explicit one is a steering cast: `MATCH-PENDING`.
- **A local copied from a parameter is merged into it only when the copy is the function's first statement.** Recorded in `v0`, with the saved
  registers rotated: move the copy below the first statements (`tsm = (ccTscb *)data;` in `ccThDrainEnemy`, which took five casts out).
- **A constant that fills a register too early or late can have gone into a loop counter as well:** `m_StratProc = n = 1;`
  (`Data_Control::Init`; Vol. 1 agrees).
- **A test on the member, then the assignment:** `if ( m->n ) { int sc = m->n;` or `switch ( info->enemy ) { default: lv = info->enemy;` records the local in `v0`, set
  from the kept expression; `v = m; if ( v )` gives it a register (`GtNewMenuDisp`, `ccAI::Brains`).
- **A recorded local "nothing reads", and `return` with a constant in each `case`:** try `n = 40; return n;` (`ccGetArmsEffectAttribute`).
- **`x = f(); x %= n;` isn't `x = f() % n;`**: the two take different registers. A recorded local nobody uses
  (`int m`, `int ret`) is often the constant or call result the code repeats: give it that value first.
- **`x = member; x = x * k;` isn't `x = member * k;`**: the first moves the converted result into a register of its own, the
  second leaves it in `v0` (`Kyvia_HellE_Damage`). Try it where the permuter wants a dead store to the result.
- **A store the compiler drops can still decide a register.** `allEnd = 1;` in `case 1:` leaves no instruction, because the
  register of the `case` test already holds 1; without it `allEnd` counts as set from the function's start on and can't share that
  register (`ccTreeSummonsElement::Main`). So a flag that seems never to be set, with a free line in retail's table: look for its
  ordinary first value.
- **A store through a union member of the other signedness makes a temporary that takes the local's number:** `ui32[3] = kick` for an
  `unsigned int kick`, not `i32[3]` (`ccLattice::MakePacket`: 72 words to 2). `regs` shows it as a local merged with a temporary.
- **A typed `static const int` index isn't a literal one.** `q[QUAT_Z]` with a typed constant takes other registers than `q[2]`
  or an enum's `q[Z]` (`ccQuaternionToMatrix`). A permuter state that puts an index into `new_var` points to it.
- **A test whose block leaves no code keeps its variable alive up to there** for the register allocator: `if ( x ) { y = 0; }`, `y` unread. Its sign is
  `regs` asking for more neighbours on a local that has no later use (`SimplePlayStream`). It proves a test, not its wording: `MATCH-PENDING`.

## Expressions and evaluation order

- **Where an order difference comes from.** The scheduler breaks a tie between ready instructions by
  deadline, then successors released, then critical path, and on an exact tie keeps the earlier one
  (recovered from MW 3.0.1 b210 by github.com/Raikaru/mwccps2-debugger; our 2002 build agrees on that repo's
  `scheduler_ready_tie` A/B, not proven further). So same operations in a different order usually come from
  the frontend's evaluation order, not the scheduler: look at helpers, expression shape and statement order.
  First suspects by what differs: same operations, different order: evaluation order or block construction;
  same order, different registers: live ranges or coloring; different extensions: types, casts, parameters;
  different block order, or a branch that lands in another block: control-flow shape; only relocation fields:
  symbol or address identity.
- **Retail works a value out again where ours keeps it (or the reverse).** Found with small probes of this compiler,
  so leads, not proof: a `volatile` asm anywhere in a function ends common subexpressions for the whole function; a
  store that may alias ends the sharing of member loads at its place, but not of plain sums, and `ccASSERT`, assembly as a whole, ends neither (probes; `DUNGEON::MakeRoom`). The three
  `ccASSERT( 1 )` of `WORLD::DrawMiniMap` still make its sums new; why there and not in a small probe isn't known (the block pass at `0x4c1130` keeps an unreachable block only for an asm in it); a value's register priority grows with the inline depth of its uses. Look for
  the genuine helper that explains it (an asm helper the function should use, an accessor at each use, a plain
  member read an existing accessor covers: `game->GetDungeon()`). An assertion or a dead read invented for this is
  a stand-in: `MATCH-PENDING`.
- **In a function with a `volatile` asm, a load is shared only along blocks that fall through** (probe): a load retail repeats
  after a test means that another branch reaches it, or that one of the two reads is through a `const` access (`ccGetCharType( const ccChar &ch )`: `CamCtrl`).
- **`a > 9` and `a >= 10` aren't the same.** The first puts its test in `at` (`slti at`), the second in an ordinary register
  (`slti v1`), so retail shows which one the original wrote; a wrong one also moves the registers after it. `<` and `<=`
  compile alike in a plain `if`, not in every `&&` chain (`AddSpcItemSub`): try both there.
- **Zero tests differ by spelling.** On a float, `if ( x )` and `!x` compare `x` with zero (`c.eq.s x,zero`), `x != 0.0f` and
  `x == 0.0f` zero with `x`. On an integer the code is the same but the registers can differ: `eos->code == 0 && ret == 0`, not
  `!eos->code && !ret`, closed `ccEvent::CheckOpen`. An if/return inline and a ternary one can differ the same way.
- **An operation retail's code performs belongs in the source, even one that changes nothing:** `dsll32`/`dsrl32` on an
  `unsigned int` is a 64-bit mask, `event & 0xffffffffUL` (an `unsigned int` literal folds away: `ccSysMenu::ItemsFunc`); an `andi 0xff`
  on a byte is `check & 0xff` (`BreakMirror::Mbreak`). Write the mask plainly, with the instruction in a comment; an extra
  parameter or a pass-through helper for it is a stand-in. This holds only where the instruction is there: a cast or a mask that merely moves
  a load or a register stays `MATCH-PENDING`.
- **What a cast to the type a value already has does** (read in the compiler at `0x4ef8a0`, `0x4a0660`, and seen in its expression trees):
  it keeps a node of its own, which adds 1 to the cost and puts its operand into a register at once, where a plain member or array waits until
  it is used. A float operation takes its right operand first only when that costs more than the left's plus 2: an object 0, a load 1, a
  constant 1, `+`/`-` the sum plus 1, `*`/`/` the sum plus 2, a call 10. So a global's member (1) is cheaper than one reached through `this`
  or a pointer: count both sides before trying spellings.
- **Between equal `float` or `char *` types only a written cast makes a cast node** (read at `0x4f11c7`, `0x4ef990`; other makers are for integers,
  array decay, base classes): implicit conversions drop it. A reading, not proof (`DrawCur`, `cameraMain`, `animEnemy`).
- **A cast to the type a value already has changes evaluation order** (that operand loads first, or a stack array is read
  through one pointer). It shows where the original had a conversion or a typed helper; by itself it is a steering cast:
  `MATCH-PENDING` (`mwBload`, `DrawCur`).
- **MW assigns whole arrays:** `bodyHit.pos = hitVec;` between two `float[4]`, or `*Getpos = pos;` through a pointer to one. The code is that
  of a structure assignment, four loads and then four stores from one base. Where retail has it, try the plain assignment of the array, or of the
  structure that holds it (`m_eai = *eai;`), before any copy helper (`kyviaGomora::Move`, `ccBossAfterImageEx::Init`).
- **Float arguments that load in one order at every call of a function, or change at all of them at once between the discs, come from one
  expression in a header:** default arguments (`ccScFade::EntryFlash`: the whole screen). An accident of the uninitialized byte varies from site to site.

## Statements and blocks

- **`S` rows of a matched function name statements ours has joined** (`lines -m`). They explained most of the
  "nothing reads it" locals that could be explained: `dd = MoveP2P( ... );` and then the test of `dd` (`ActInTown`), `n = memberID[i];` (`SetParty`), `id1++;` on a
  line of its own (`DispSquareTag`), nested `if`s for a `&&` chain.
- **Two conditions of an `&&` on two retail lines are either two nested `if`s or one wrapped condition.** The code is the same, by every compiler here,
  so only the closing braces tell: retail has each on a line of its own, and a nested `if` needs one line more after the block. No spare line
  there: one condition. A spare line alone proves little, since about 60% of plain `if`s have one too. `nestifs` makes the test for a whole
  unit against its plain `if`s and splits (`-w`) what is at least 90% likely; three or more lines are mostly one wrapped condition
- **A condition with `||` over three lines, two or three apart, before a body that runs to the end of the function** is a chain of early returns: `if ( affectType != 21 ) { if ( actForbid == 2 ) { return; } if ( lockPlayer ) { return; } }`
  (the `Affect` functions of nine bosses). `lines -m` shows it as an `S` row with two or more numbers.
- **A recorded `float` or `int` nothing reads, where retail has two lines for one statement of ours,** holds the value in between: `lf = ...; lfix = lf;` (`ccEnemyL::animColor`), `proccess = actProccess++; if ( proccess > 60 )` (`ccBoss03::OnThinkLeafDrop`).
- **`J` rows of like blocks whose calls differ in number or kind** are statements the original wrote on one line, not a helper (the thunder of `kyvia02` and `kyvia03`).
- **A halt whose test and store have a line each** is `if ( !x ) { ccASSERT( 0 ); }`; on one line, `ccASSERT( x )`.
- **An `S` row on the head of a `for`** (its first value on a line of its own) means that the original set the counter in a statement before the loop
  (`eventSub`, `ccEventFlagSet`).
- **Locals are declared in the middle of a `switch`, under a `case` and without braces,** and a later `case` may use them (`DataDrainMenu`'s `r`). Signs: the debug info's
  order is the order of such declarations, and retail has free lines right after the `case` label.
- **The original's blocks show in the debug listing too:** locals of a `case` or a loop body are listed with their block. Declared there, as retail's, the use of a local
  nothing seemed to read turned up (`target` in the bosses' `ExecPatternIndex`). `census -o` lists every matched function whose order or blocks differ.
- **A chain of `!=`/`==` tests against scattered constants is a `switch`:** its labels are tested from the last to the first
  (`ccCheckDustColor`).
- **`do` and `for` align the heads of the loops inside them**, with a `nop` before each; an outer loop by `goto` doesn't
  (`HeuristicType1`). Only where retail lacks the `nop`s and its line table leaves room for a label.
- **A gap in retail's line numbers can be statements with no code.** Recorded locals nobody seems to use, and a run of
  unused line numbers in `lines` before the first use: constants set there and folded into later expressions
  (`setImageTag`: `dsax = 0; rrw = 16; ...`, then `dsax + i * 16`). Try that before a helper or a neutral initializer.
- **A jump retail keeps, to a `break`, a loop exit or another jump, marks a discarded value.** Our build threads or inverts
  such a branch unless its block sets a local nobody reads. Look for the ordinary statement that does: `delete p; p = 0;`
  (`ccDamUprStr::CtrlAll`), or a call written as an expression whose value is dropped, `f() == 0 ? g() : 0;`, which `lines`
  shows as one retail line holding both calls (`ccSeOn`). `lines` also shows whether retail has a free source line there.
  Where nothing says what the statement was, a guessed one is a stand-in: `MATCH-PENDING`.
- **A test retail keeps without a block:** when the next statement is on the very next line, the lost body stood on the line of the `if`.
- **What keeps a block that has no code:** a value given to a local nobody reads, a test whose two ways end in the same place
  (`if ( mode == 2 ) break;` before a `break`), a getter called through a pointer with its result dropped. An empty statement,
  a plain read, a self-assignment and `ccASSERT( 1 )` leave no code. In `if ( c & 1 ) { d = 1; }` with `d` unread the branch
  goes and the `andi` stays. When the statement can't be told from the evidence (a clamp of the only local tested can:
  `OnThinkCountDown`), it is a stand-in.
- **A load on the line of the statement before it, ahead of where its value is first used,** is what a dropped test leaves: with two conditions, an `else`, a `goto` or a
  dropped call in its block, the test goes and the load it shares with a later use stays, without a line of its own (`ccAISystem::SendMessage`). An empty `if` with one
  condition leaves nothing. An unrecorded local that fits such a load is the wrong answer: look for the test.
- **A retail line that holds only the load of `this`** is what a member assigned to itself leaves (`ccBoss06`'s constructor).
- **Dead ternary copies and empty delay slots retail keeps** aren't a pass switched off. The block pass at `0x4b1600` repeats until it
  changes nothing, and what it changed keeps the later cleanup from finishing (read and seen under gdb on a probe; why isn't
  traced). A chain of `!=` tests that should be a `switch` did it (`ccPageHeight`: `SetScreenModeMain`, 545 words to 0).
- **A dead store is source when retail's code shows it:** `AddSpcItemSub` has half of a constant's load on a source line of its
  own, before the assignment that replaces it. Without such a trace it is a stand-in.
- **A store or test our compiler drops can still have its code in Vol. 1:** read `sister jp1` around every guessed statement and every local
  nothing reads (`cset = 1;`, `reserveSE1 = 1;`). A recorded local nothing seems to read may also have held a value that was folded: look for
  free lines before its use (`n0`, `n1` of the option menus: the window's place, then the text's).
- **A constant local can leave no record.** `int START = 30;` that gets no register is loaded again (`li`) at each use, and the
  debug info has no entry for it: ours lacks it too, so `census` can't tell, and `regs` shows it with cost 0. Look for it where retail
  loads the same constant again where a literal would be folded into the sum (`TornadoSystem`; `UpheavalSystem`'s 14).
  `daddiu rN,zero,4` before an `addu` can be such a constant times 3.

## Locals and the debug info

- **Recorded locals can be right in every register and have each other's meaning** (`SummonsSystem`'s `s` and `sp`): check each
  local's scope and first line in `lines` against what the source uses it for.
- **Exact code doesn't prove which of two locals is which:** two names can be swapped in every use, and the records tell (`locals -m`, `~`).
- **A recorded pointer that seems unread, beside a walking element pointer,** can be the pointer the code walks through: `elm = &elements->elm;`, then every
  access through `elm` (`ccDarkSummonsElement::Main`). Likewise a local recorded in a register that ours leaves empty may only need an `unsigned int` parameter
  where it is passed, and two getters where ours has one helper with two parameters (`tim`: 15 staff-roll functions).
- **An array that ends up without storage leaves no debug record,** ours included, so dead stores into one can be source, where a dead scalar would be
  recorded. They count only with a trace: free lines in retail's table, one for each store, and a sister function with the same statements
  (`EntryBreakObjectMain` has `SetObject`'s six, `MakeRoom` `SetRoom`'s third). Such a store of a constant can also decide, far below, whether
  that constant is kept in a register (`MakeRoom`).
- **Where local arrays go** (probes, so a lead): one of 16 bytes or more is aligned to 16 and placed first, the caller's before the
  inlined helpers'; smaller objects come after all of them. Retail has three `char[30]` name buffers of `entctrl` after the helpers',
  one at sp+232, not a multiple of 16. `aligned( 8 )` gives that (LOCAL-ALIGNMENT ruling).
- **Why a local array sits at a multiple of 8** (read at `0x434960`, `0x459000`): a local of 16 bytes or more gets 16 unless its declaration or its
  typedef carries an `aligned` attribute; `#pragma align` moves globals only.
- **What a stack slot's size tells:** a spilled value handed to an inline helper's parameter gets 16 bytes, aligned to 16; an ordinary
  spilled local, or the first element of a small array kept in registers, 4. So unused words between slots are no hidden local, and
  each slot shows whether its value went through a helper. A frame of the wrong size: compare the slots, not the count (`Execute`).
- **A stack slot no local explains** can be the compiler's own: a repeated expression (`n0 & 0xe0` in three conditions) it keeps.

## Compiler state

- **Float constants loading in the wrong order: the uninitialized byte.** For a float constant built with
  `lui`/`ori` + `mtc1` (`,p` units) the compiler's cost pass never writes the node's "contains a call" byte,
  which makes code generation evaluate that operand first. In the original compiler the byte holds whatever the
  heap held from earlier functions, so retail's float-load order records an accident of its build that no source
  spelling decides. The patched compiler clears the byte, except in the functions `config/uninit/<unit>.tsv` lists,
  whose constants (numbered as `uninit` numbers them) take the flags retail's bytes show. When float loads come
  out in the wrong order and nothing else differs, run `uninit -w UNIT SYMBOL`: a set that makes the body exact
  goes into the unit's table, and the function counts (UNINIT-TABLE ruling, Code-rules profile). Never fit source to
  the byte, and never use a row to settle a difference with any other cause. A typed `static const float`
  (`fPI`, `calc.h`) is a different load: use it only where `uninit` shows the order doesn't hang on the byte.
- **`a2` where our build uses `a0`, before a float-to-int conversion: the helpers' register record.** The
  compiler records which integer registers its runtime helpers take arguments in, treats every call to such a
  helper as reading all of them, and never clears the record, not even for the next file of the same run. After
  one double-precision or 64-bit multiply/divide helper (`dpadd`, `_dpfgt`, `__muldi3`: `a0` and `a1`), every
  later `fptosi`/`fptoui` call in the run keeps temporaries out of `a0` and `a1`. A retail function earlier in the
  unit that calls one sets the record by itself: write or unpark that function first. Where no surviving
  function does (`waterUVModifi` is the first of its unit), the unit was compiled with the record already set, by
  an earlier file of the run or a function the linker dropped, which no source shows: it goes into
  `config/helper-regs.tsv`, and the Makefile builds it with a compiler that starts that way. `helperregs UNIT`
  shows what the record changes. Never add a function or an expression to set it.
- **Two causes can hide each other.** Judge an `uninit -t` set by the words unpaired, not the words differing, and with the missing
  inline calls restored: `ccSetupGameCtrl` got worse by words differing while its set was right.

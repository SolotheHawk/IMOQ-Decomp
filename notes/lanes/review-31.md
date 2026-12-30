# lane review-31: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Verdicts

| item | verdict | reason in one line |
|---|---|---|
| PROVISIONAL-PRAGMA, ten merged copies | **Replaced** (needs the Makefile patch) | the engine headers were a precompiled header built at `-O2,p`; plain in-class bodies are exact, `~ccMorpher` included |
| PROVISIONAL-NOINLINE, StoreDLNode | **Improved** | the pragma was `dont_inline`: `auto_inline off` would expand AddPacketBack, whose body is in that header |
| PROVISIONAL-VOLATILE, all five | **Improved** | a plain short loses the 16-bit wrap in this compiler, a reason for the word; a pointer to the local is exact too, so the word itself is not proven |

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

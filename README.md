# .hack// IMOQ Decompilation

A matching decompilation of the four original **.hack//** games for the PlayStation 2 (CyberConnect2 / Bandai, 2002-2003):
**I**nfection, **M**utation, **O**utbreak and **Q**uarantine. The goal is C++ source that the original compilers turn back into
the retail games' code, byte for byte, and that reads as closely as possible to what the original team wrote.

The games grew out of one another, so one source tree serves all four. **Every function of Infection's own code is matched.** The
work stays on Infection until its source is as close to the original as the evidence allows; the other three come after it.

This repository holds no game data. To build or check anything you need your own copies of the games.

## Status

![Progress](docs/progress.svg)

<!-- figures:begin series -->
| game | functions matching | of the code bytes |
|---|---|---|
| **Infection** (Vol. 1) | 4,462 of 4,462 | 100% |
| **Mutation** (Vol. 2) | 4,031 of 4,615 | 70% |
| **Outbreak** (Vol. 3) | 3,200 of 4,688 | 42% |
| **Quarantine** (Vol. 4) | 3,133 of 4,736 | 40% |
<!-- figures:end series -->

Work on Mutation has begun, with its class layouts and the functions that nearly matched. Nobody has worked on Outbreak or Quarantine yet: their figures are what
the shared source gives when it is built for them.

### Infection

<!-- figures:begin status -->
**All 4,462 functions of Infection's own code are matched**, 100% of its 2,783,960 bytes.

With retail's own bytes for the vendor libraries and the data, the rebuilt executable and its four overlays are
identical to retail's. So are all 2,322 data objects defined so far.
<!-- figures:end status -->

- **What the total covers:** the game and its engine, in the main executable and four overlays. Sony's SDK and Metrowerks'
  runtime library are vendor code and aren't decompiled. One function that was written in assembly is left out of the
  count.
- **What the build makes:** compiled objects, which the project's own tools place into copies of the retail images and
  compare. It doesn't link a game you can run, so link order and where the data sits aren't proven.

### Mutation, Outbreak and Quarantine

- **No symbols.** Infection's disc still has its symbols and debug info; these three don't. Their functions are found and named by
  comparing them with Infection and with the Japanese Vol. 2 and 3, which have theirs too. So the names, and to a small
  degree the totals, are deductions.
- **What a match means here:** every instruction agrees, and every use of a name leads to the same address in the whole game.
  Data isn't compared yet, and the code rules below are only applied to Infection.
- **Compiler state:** 136 of Mutation's matches have a row in the float tables and 42 in the helper-register table, Infection's and
  its own (`config/mutation/`), as described under Infection.
- **Compilers:** Mutation was built with Infection's compiler, the other two with a later one. One engine file doesn't
  compile with that one yet and counts as open.

## What counts as matched

Identical bytes are not enough. A function also has to read as genuine source: no code that exists only to steer the
compiler, no assembly except where the original evidently had it, and no local variable that retail's debug info lacks.

Two kinds of match need explaining:

- **Matches that rest on a patched compiler.** Some of the original's output depends on state the compiler carried over
  from code it had compiled earlier, which no source can express. The build uses a patched copy that sets that state from
  tables in `config/`, one row per affected function or unit, and the source stays ordinary.
- **Provisional matches.** These are byte-exact, but something in them isn't proven to be the original's:
  - a `#pragma`, `volatile`, `goto` or cast that the retail code fits, but that nothing else confirms;
  - a plain statement standing in for one that retail shows was there, but not how it was worded.

  Each is marked `RULE-EXCEPTION` in the source with its evidence, and will be looked at again.

<!-- figures:begin rest -->
Today 180 matches rest on `config/uninit/`, 46 on `config/helper-regs.tsv`, and 28 are provisional.
<!-- figures:end rest -->

## What is left

For Infection:

- **Closer to the original source.** Exact code can still come from source the original team didn't write. The game's debug
  info records variables, their registers and the source line of each instruction, and many matched functions still
  differ from it in small ways: two statements joined in one, a helper function written out, variables declared in another
  order.
- **The provisional matches:** find the original wording, or better evidence.
- **Data and linking:** define the remaining data, and link the whole program from source.

Then the rest of the series: the functions that changed from game to game, and the ones each game added.

## Setup

You need Linux on x86-64 with `bash`, GNU `make`, `gcc`, `perl` and GNU `awk` (`python3` and `gdb` only for optional tools).
Put these in place; all of them are git-ignored and must never be committed:

| item | where it goes |
|---|---|
| **Infection:** `SLUS_202.67` and `DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG` from your own disc | `iso/` (keep the `DATA` folder) |
| optional, the same files of **Mutation** (`SLUS_205.62`), **Outbreak** (`SLUS_205.63`), **Quarantine** (`SLUS_205.64`) | `iso/mutation/`, `iso/outbreak/`, `iso/quarantine/` |
| optional, as further evidence: the Japanese Vol. 1 (`SLPS_251.21`), Vol. 2 (`SLPS_251.43`) and Vol. 3 (`SLPS_251.58`) | `iso/jp1/`, `iso/jp2/`, `iso/jp3/` |
| Metrowerks CodeWarrior PS2 3.0.1, build `020123`, from [decompme/compilers](https://github.com/decompme/compilers/releases) | `compilers/mwcps2-3.0.1-020123/` |
| for Outbreak and Quarantine: build 3.0b38, `030307`, from the same place | `compilers/mwcps2-3.0b38-030307/` |
| [wibo](https://github.com/decompals/wibo) 1.2.0 (`wibo-x86_64`), which runs the Windows compiler on Linux | `tools/bin/wibo` |
| [binutils-mips-ps2-decompals](https://github.com/decompals/binutils-mips-ps2-decompals) v0.10 | `tools/binutils/` |
| optional: [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (needs `python3`) | `tools/permuter/` |
| optional: [Ghidra](https://ghidra-sre.org) 12.2 with its own JDK 25 and [ghidra-emotionengine-reloaded](https://github.com/chaoticgd/ghidra-emotionengine-reloaded) | `tools/ghidra/` |

Build Infection:

```bash
make -j12
```

Confirm that you have the right compiler:

```bash
tools/probe/pin_check.sh
```

Compare one file with retail, function by function, or list where its statements still differ from the original's:

```bash
tools/scripts/match source/area01.cpp
```

```bash
tools/scripts/lines -m source/area01.cpp
```

Run every check (needs a committed tree):

```bash
tools/scripts/check
```

Build another game from the same source and see what matches:

```bash
tools/scripts/port mutation
```

## Finding your way around

| path | what |
|---|---|
| `src/source/`, `src/system/` | the game and engine code, laid out like the original tree |
| `include/` | one header per module; `include/sdk/` holds SDK declarations rebuilt from the debug info |
| `config/` | the function tables (Infection's, and one folder for each other game), compiler flags and compiler-state tables, each with its evidence |
| `tools/` | the project's own tools: C programs in `src/`, the commands in `scripts/` |

A function that stops matching is kept under `#ifdef NON_MATCHING`, with a note on what differs, and the default build leaves
it out. Today only the C version of the assembly function stands there.

**[AGENTS.md](AGENTS.md) is the full guide:** the commands, the workflow and the rules. Read it before changing anything.
[docs/compiler-notes.md](docs/compiler-notes.md) says what the compiler does with a spelling, and
[docs/rulings.md](docs/rulings.md) which exceptions count and why.

## How this is made

The matching is done with [Claude Code](https://claude.com/claude-code), which follows `AGENTS.md` and the
decompilation skills credited below. Every claim of progress comes from the tools in this repository, not from the AI.

## Credits

- [lemiur/Game-Decompilation-Skill-For-Claude](https://github.com/lemiur/Game-Decompilation-Skill-For-Claude)
  (CC BY 4.0): the Claude Code skills this project's method and `AGENTS.md` follow, adapted here with rulings of its
  own.
- [decompme/compilers](https://github.com/decompme/compilers), behind [decomp.me](https://decomp.me): the packaged
  compiler.
- [sozud/mwcc-decomp](https://github.com/sozud/mwcc-decomp) (CC0) and
  [sozud/mwcc-info](https://github.com/sozud/mwcc-info): the starting point for working out which compiler the games
  needed.
- [mwccps2-debugger](https://github.com/Raikaru/mwccps2-debugger) (Raikaru): findings on the compiler's instruction
  scheduler.
- [decompals](https://github.com/decompals) for wibo and the PS2 binutils, simonlindholm for decomp-permuter, and the
  authors of Ghidra and ghidra-emotionengine-reloaded.

## Legal

This is an unofficial fan project, not affiliated with or endorsed by CyberConnect2, Bandai Namco or Sony.
*.hack//* and everything in the games belong to their owners. The repository holds no game data, disc images,
compilers or SDK files: the source and headers are reconstructions written for study. The tools and build files are
MIT-licensed; the reconstructed source and headers are not (see [LICENSE](LICENSE)).

# .hack// IMOQ Decompilation

A matching decompilation of the original .hack// series for the PlayStation 2, starting with its first game.

The finished part is a matching decompilation of **.hack//Infection Part 1** (PlayStation 2, NTSC-U, `SLUS_202.67`, CyberConnect2 /
Bandai, 2002): C++ source that the original compiler turns back into the retail game's code, byte for byte.

**Every function of Infection's own code is matched.** The work goes on, to bring the source closer to what the original
team wrote (see [What is left](#what-is-left)).

This repository holds no game data. To build or check anything you need your own copy of the game.

## Status

![Progress](docs/progress.svg)

<!-- figures:begin status -->
**All 4,462 functions of the game's own code are matched**, 100% of its 2,783,960 bytes.

With retail's own bytes for the vendor libraries and the data, the rebuilt executable and its four overlays are
identical to retail's. So are all 2,322 data objects defined so far.
<!-- figures:end status -->

- **What the total covers:** the game and its engine, in the main executable and four overlays. Sony's SDK and Metrowerks'
  runtime library are vendor code and aren't decompiled. One function that was written in assembly is left out of the
  count.
- **What the build makes:** compiled objects, which the project's own tools place into copies of the retail images and
  compare. It doesn't link a game you can run, so link order and where the data sits aren't proven.

## The rest of the series

The later games grew out of the same source, so all four share one source tree, and `GAME` picks the one to build.

| game | state |
|---|---|
| **Infection** (Vol. 1) | all code matched |
| **Mutation** (Vol. 2) | just started: 3,493 of 4,617 functions (50% of the code bytes) match from Infection's source as it stands |
| **Outbreak** (Vol. 3), **Quarantine** (Vol. 4) | not started; the compiler that built them is identified |

These discs carry no symbols, so their functions are found and named by comparison with Infection and the Japanese Vol. 3. With
Mutation's program files in `iso/mutation/`:

```bash
tools/scripts/port mutation
```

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

- **Closer to the original source.** Exact code can still come from source the original team didn't write. The game's debug
  info records variables, their registers and the source line of each instruction, and many matched functions still
  differ from it in small ways: two statements joined in one, a helper function written out, variables declared in another
  order.
- **The provisional matches:** find the original wording, or better evidence.
- **Data and linking:** define the remaining data, and link the whole program from source.

## Setup

You need Linux on x86-64 with `bash`, GNU `make`, `gcc`, `perl` and GNU `awk` (`python3` and `gdb` only for optional tools).
Put these in place; all of them are git-ignored and must never be committed:

| item | where it goes |
|---|---|
| `SLUS_202.67` and `DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG` from your own disc | `iso/` (keep the `DATA` folder) |
| Metrowerks CodeWarrior PS2 3.0.1, build `020123`, from [decompme/compilers](https://github.com/decompme/compilers/releases) | `compilers/mwcps2-3.0.1-020123/` |
| [wibo](https://github.com/decompals/wibo) 1.2.0 (`wibo-x86_64`), which runs the Windows compiler on Linux | `tools/bin/wibo` |
| [binutils-mips-ps2-decompals](https://github.com/decompals/binutils-mips-ps2-decompals) v0.10 | `tools/binutils/` |
| optional: [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) (needs `python3`) | `tools/permuter/` |
| optional: [Ghidra](https://ghidra-sre.org) 12.2 with its own JDK 25 and [ghidra-emotionengine-reloaded](https://github.com/chaoticgd/ghidra-emotionengine-reloaded) | `tools/ghidra/` |

Build everything:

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

## Finding your way around

| path | what |
|---|---|
| `src/source/`, `src/system/` | the game and engine code, laid out like the original tree |
| `include/` | one header per module; `include/sdk/` holds SDK declarations rebuilt from the debug info |
| `config/` | the function table, compiler flags and compiler-state tables, each with its evidence |
| `tools/` | the project's own tools: C programs in `src/`, the commands in `scripts/` |

A function that stops matching is kept under `#ifdef NON_MATCHING`, with a note on what differs, and the default build leaves
it out. Today only the C version of the assembly function stands there.

**[AGENTS.md](AGENTS.md) is the full guide:** every command, the workflow, the compiler's quirks and the project's
rulings. Read it before changing anything.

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
  [sozud/mwcc-info](https://github.com/sozud/mwcc-info): the starting point for working out which compiler the game
  needed.
- [mwccps2-debugger](https://github.com/Raikaru/mwccps2-debugger) (Raikaru): findings on the compiler's instruction
  scheduler.
- [decompals](https://github.com/decompals) for wibo and the PS2 binutils, simonlindholm for decomp-permuter, and the
  authors of Ghidra and ghidra-emotionengine-reloaded.

## Legal

This is an unofficial fan project, not affiliated with or endorsed by CyberConnect2, Bandai Namco or Sony.
*.hack//Infection* and everything in the game belong to their owners. The repository holds no game data, disc images,
compilers or SDK files: the source and headers are reconstructions written for study. The tools and build files are
MIT-licensed; the reconstructed source and headers are not (see [LICENSE](LICENSE)).

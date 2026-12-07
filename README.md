Kero
====

A byte-matching decompilation of **Ribbit King** for the Nintendo GameCube (`GKREB2`, USA). 

This repository does **not** contain any game assets. You need your own copy of the game.

Ribbit King has been my favorite party game ever since its release. It’s a game of skill, not just chance, but it also features enough randomness that a new player who has never tried the game before can stand a chance against a pro. It’s cute and inviting, with lots of variety. The game has dozens of glitches, but almost all of them are _funny_ and improve the experience.

`port/` builds the game as a desktop program for Windows, macOS and Linux, leveraging the incredible Aurora translation layer; see `port/README.md`.

The `120hz` branch is an enhanced version with widescreen support and an unlocked framerate, as well as fixes for some visual errors like transparent objects drawing out of order. Gameplay is unchanged—the core simulation is still running at 30hz, and glitches were intentionally left as-is.

The `wii` branch is an experimental Wii version of the game, also supporting widescreen and running at 60fps. This runs well on real hardware, but reaching a steady framerate required lots of additional optimization work, above and beyond what was done in the shipping game. This requires the Homebrew Channel.



Development
--------

I was unable to find symbols or debug maps. The game only shipped on two platforms, and both were stripped and had no sign of assertions. All symbol names are derived from scratch, based on what the code does.

To my surprise, a significant chunk of the game is dedicated to implementing a small stack machine. Like the rest of the game, the VM code is also completely stripped of symbols or debug information. I put together a tool which can decompile the VM code as well into a simple C-like representation, but not a full script compiler. The value-add of the scripting language does not seem very high to me; it’s mostly used for map initialization and simple state machines.

I am extremely grateful to the developers of decomp-toolkit and m2c, as this gave me a starting point and a framework to extend. Once things were set up properly, the vast majority of the actual decompilation work was done by Claude Code, often in unattended overnight runs. My job became keeping agents on the rails, reviewing their work for flaws, guarding against fake-matches, and giving the agents new levers to use in hill-climbing. 

Even with AI assistance, it’s not easy to reach 100% match if you insist on reasonable code; it was much easier to reach a “provably equivalent” state with only minor register swaps remaining. When I was almost ready to throw in the towel, a community member pointed me towards a disassembled version of CodeWarrior which was instrumental in resolving several close calls. The last few matches were unlocked by looking for the equivalent code in the PS2 version of the game and using that for inspiration, since it was the same input C but run through a completely different compiler.

The decomp has some room for improvement. For instance, the Japan and Europe builds would certainly be easy followups, and the bonus video disc is likely to use the exact same game-menu state machine, loaders, and video playback code. PRs accepted if anyone in the community wants to chip in.


Building
--------

1. Install the dependencies in [docs/dependencies.md](docs/dependencies.md) (Python and Ninja; the compilers are
   downloaded by the build).
2. Extract the game disc into `orig/GKREB2/` so that `orig/GKREB2/sys/main.dol` exists. Copy the disc's `files/`
   folder too if you want to run the asset tools or `tools/kerovm_decompile.py`.
3. Run `python configure.py`, then `ninja`.

`ninja build/GKREB2/ok` links `main.dol` and checks it against `build.sha1`. It passes only when it prints
`main.dol: OK`; "ninja: no work to do" means the check did not run. To force a fresh link and check:

```
rm -f build/GKREB2/main.elf build/GKREB2/main.dol build/GKREB2/ok
ninja build/GKREB2/ok
```


How the build fits together
---------------------------

- `orig/GKREB2/` is the retail game. It is never modified.
- `config/GKREB2/splits.txt` says which address range of the retail DOL each source file owns;
  `config/GKREB2/symbols.txt` names every symbol with its address and size. After changing either, run
  `rm build/GKREB2/config.json` so the next `ninja` re-splits.
- The split produces `build/GKREB2/obj/<path>.o`: the retail code and data for each file, cut out of the DOL.
  `ninja all_source` compiles every `src/<path>.c` to `build/GKREB2/src/<path>.o`.
- `python tools/compare_objects.py --baseline tools/compare_objects.baseline.txt` compares every object with its
  retail split, symbol by symbol. Use it when `ok` fails on a new machine: differing functions in compiled units
  mean the compiler differs; data symbols or assembled units point at the assembler or linker.
- `python tools/build_test.py` builds a bootable disc folder for Dolphin in `build/test/`.


Documentation
-------------

The documentation is AI-generated and so will occasionally make absurd claims; I have read through it but have not attempted to untangle every last bit of weirdness.

- [Game state flow](docs/game_states.md)
- [The frogs](docs/frogs.md), [actor codes](docs/actor_codes.md), [bottle caps](docs/bottle_caps.md),
  [Gashapon prize odds](docs/gashapon.md) (generated by the `tools/build_*` scripts named in each file). We also now have conclusive proof that shaking the Gumbah-goo machine does nothing.
- Event scripts: [disassembled](docs/event_scripts/README.md) (`tools/kerovm_sim.py`) and
  [decompiled to C-like code](docs/event_scripts_c/README.md) (`tools/kerovm_decompile.py`). The menu and tutorial
  `.db` files are not dumped there; run the tools on them from `orig/GKREB2/files/`.
- [Gecko code](docs/gecko_jp_title_screen.txt) that shows the unused Japanese title screen

The build system ([decomp-toolkit](https://github.com/encounter/decomp-toolkit)):

- [Dependencies](docs/dependencies.md)
- [`symbols.txt`](docs/symbols.md), [`splits.txt`](docs/splits.md)
- [Common BSS](docs/common_bss.md), [`.comment` section](docs/comment_section.md)
- [Setting up a Windows machine](docs/worker_setup_windows.md) for the compiler-oracle tools in `tools/oracle/`

Contributions
-------------

Ribbit King links the same Nintendo SDK, Metrowerks runtime and sound engine as many other GameCube games, and
other decompilation projects had already done that work. Rather than decompile it again, we took their source and
adjusted it to the versions this game shipped with. Thanks to everyone who worked on these projects.

- **[doldecomp/dolsdk2004](https://github.com/doldecomp/dolsdk2004)** (doldecomp): the Dolphin SDK headers and
  sources in `include/dolphin` and `src/dolphin`, including CARD, EXI, OS, DVD, ARQ and GX. Ribbit King uses an
  older 2003 revision of the SDK, so some files carry small blocks for the differences.
- **[projectPiki/pikmin2](https://github.com/projectPiki/pikmin2)** (projectPiki): Pikmin 2 links the same build of
  the Dolphin SDK, so it was our first source for the SDK headers and for VI, DVD, EXI BIOS, OS, CARD, GX and pad
  code before the move to dolsdk2004. Also MSL headers and sources (including `errno.h`), the PowerPC EABI runtime,
  the OdemuExi2 debugger driver and the AMC stubs.
- **[ACreTeam/ac-decomp](https://github.com/ACreTeam/ac-decomp)** (ACreTeam): the whole MetroTRK debugger library in
  `src/TRK_MINNOW_DOLPHIN`, and some MSL functions such as `__two_exp`.
- **[zeldaret/tww](https://github.com/zeldaret/tww)** (zeldaret): MSL and SDK functions not covered by the projects
  above, such as `OSGetLanguage`, `dvdFatal.c` and `math.h`'s inline `sqrt`.
- **[yannicksuter/smstrikers-decomp](https://github.com/yannicksuter/smstrikers-decomp)** (Yannick Suter): MSL's
  `qsort`, `floor` and `wcstombs`, and the runtime's `__div2i`.
- **[AxioDL/musyx](https://github.com/AxioDL/musyx)** (AxioDL): the MusyX sound engine in `src/musyx` and
  `include/musyx`, built as version 2.0.0, along with its header layout and the names of its constants. It is MIT
  licensed; its license is kept in `include/musyx/LICENSE.axiodl`.
- **[doldecomp/ttyd](https://github.com/doldecomp/ttyd)** (doldecomp): our first copy of MusyX came from the Paper
  Mario: The Thousand-Year Door decomp's `libs/musyx` before we switched to AxioDL's repository. The DSP microcode
  in `dsp_import.c` is still ttyd's copy.
- **[zeldaret/tp](https://github.com/zeldaret/tp)** (zeldaret): the function and field names for the THP movie
  player in `src/thp`.
- **[encounter/dtk-template](https://github.com/encounter/dtk-template)** (Luke Street): the build system,
  `configure.py` and the scripts in `tools/` that came with it (`project.py`, `download_tool.py`, `decompctx.py`
  and others).
- **[zlib 1.1.3](https://zlib.net/)** (Jean-loup Gailly and Mark Adler): the inflate code in `src/zlib` and its
  headers in `include/zlib`, from the original 1.1.3 release, with its copyright notices kept. The game shipped
  with this version of zlib.
- **[Doom](https://github.com/id-Software/DOOM)** (id Software): the game's memory allocator is Doom's zone
  allocator, so `src/doom/z_zone.c` uses the names and structure of Doom's `z_zone.c`.
- **[Ken Perlin's reference noise](https://mrl.cs.nyu.edu/~perlin/doc/oscar.html)** (Ken Perlin): the game's noise
  functions are Perlin's `noise1`, `noise2` and `noise3`, so `src/perlin/noise.c` follows his C code and names.


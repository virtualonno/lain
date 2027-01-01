# Lain

A matching decompilation and disassembly of **Serial Experiments Lain** (*シリアルエクスペリメンツレイン*, Pioneer LDC, 1998, PlayStation / PS1) in C and MIPS
assembly. Both discs boot the same resident executable, built byte for byte from one source tree with SN Systems'
PsyQ development kit for Sony's PlayStation Programmer Tool Runtime Library 4.3; Sony's Runtime Library modules and
the startup object are reconstructed in C and MIPS assembly in the tree alongside the game's own code and NITR-BS
decoder.

The full documentation is published as a static reference at [virtualonno.github.io/lain](https://virtualonno.github.io/lain/).

![Matching progress](https://github.com/virtualonno/lain/blob/pages/assets/progress.png?raw=true)

![Naming progress](https://github.com/virtualonno/lain/blob/pages/assets/naming.png?raw=true)

## Builds

| Disc | Region | Serial | Executable | Size | Routines | Executable SHA-256 |
| --- | --- | --- | --- | ---: | ---: | --- |
| 1 | NTSC-J | SLPS-01603 | `SLPS_016.03` | 618,496 B | 1,186 | `33e8e8f8ae7eea1a94d392dc851f639090633bcfb037de164ac5c3a39ef02f95` |
| 2 | NTSC-J | SLPS-01604 | `SLPS_016.04` | 618,496 B | 1,186 | `33e8e8f8ae7eea1a94d392dc851f639090633bcfb037de164ac5c3a39ef02f95` |

The discs differ only in the data they carry. Each is one MODE2/2352 data track:

| Disc | Disc image | Size | `.bin` SHA-256 | `.cue` SHA-256 |
| --- | --- | ---: | --- | --- |
| 1 | `Serial Experiments Lain (Japan) (Disc 1).bin` | 583,232,496 B | `8d5945945a23551a92edf10a2f852946ae579906faa4a015213afdb3aeb0ca14` | `b89b26beefade661301e8d588f5339652197f7b97f0a75517bc741e2cc12f584` |
| 2 | `Serial Experiments Lain (Japan) (Disc 2).bin` | 746,172,000 B | `a7393736ec32cc6d834c33ad6f7ca7b6f4b9847e032f1f7a7a2c3fb891bb0aa6` | `f4a2df2f86fbdc27dfe3f330d8ade8b69fc37e3f74b5f638bf6c744528145ad1` |

## State

- **The game's code is all source.** Its 46 units (39 in C, 7 of data in assembly), the startup
  (`src/lib/obj/2MBYTE.s`) and the NITR-BS decoder (`src/lib/nitrbs/INIT.c` and hand-written assembly
  `src/lib/nitrbs/DECODE.s`), built with the PsyQ 4.3 tools and linked with Sony's libraries, give the retail
  executable byte for byte. Only the game's pictures and models built into the executable (113 arrays, 106,624
  bytes) are not in the tree: the source includes them from the reader's own executable. Four calibrated headless
  PlayStation replay scenarios (6,450 frames covering XA playback, load screen, memory card save/reload round trip,
  and Disc 2 disc-identity check) match retail display, GPU primitive counts, SPU register-write digest and
  sound-RAM hash, CD reads, and virtual memory card outputs within explicit bounds
  ([docs/building.md](docs/building.md#runtime-verification)).
- **Sony's libraries are source too, checked another way.** Sony compiled Runtime Library 4.3, LIBSN apart,
  with a GNU C 2.7.2 and an assembler that no kit ships. Across the sixteen Sony library archives named in
  `config/lain/SLPS.LNK`, the tree contains 445 Sony module sources in `src/lib`: 308 C modules, including
  the SPU reverb presets and GTE lookup tables, and 137 assembly modules (including BIOS stubs, GTE
  coprocessor wrappers and fast-TMD loops, MDEC VLC and LIBSN host traps); the linker selects
  only the archive members the game references, alongside the separate `NITRBS` library. Each source module was
  checked against its archive member (or, for six non-stock LIBPAD modules, against the executable) with a GNU C
  2.7.2 built from its released source, and LIBSN's with the DOS tools of earlier kits, as an archive-object check
  distinct from what the linker places in `SLPS`. No tool of the 4.3 kit can repeat that check, so a build from
  period tools links the kit's own archives, as the game's authors did.
- **One link input is not source:** the order in which the linker placed the uninitialized globals
  (`config/lain/commons.tsv`). It follows the authors' names, which are lost.
- **What matching means here.** The executable matches when the tools turn this source into the bytes the
  retail disc holds. That is a claim about the output, not the text: where the compiler's output does not decide
  a construct, the source's form is a reconstruction, and the names are descriptive names chosen here
  ([docs/names.md](docs/names.md)).
- **Only the executable is rebuilt.** Everything else on the discs (clips, images, movies, sound, voice) is data
  the game reads, described in [docs/formats.md](docs/formats.md).

## Architecture

- 716 entries live in one 40-byte `Node` table (`gNodes`: 453 Site A and 263 Site B, with ten off-grid `Env`
  entries at `gridPos == 0`); the on-grid entries occupy 22 Site A and 13 Site B three-row levels driven by
  `RunGridMenu`'s state machines rather than a script VM ([docs/program-map.md](docs/program-map.md),
  [docs/systems/nodes.md](docs/systems/nodes.md)).
- Streamed `.STR` movies unpack custom `NITR-BS REV1.3` frames from a 32-sector ring through the MDEC slice
  callback into VRAM, while XA tracks stream via `CdlSetfilter` with sector polling in vertical blank and
  `SpuReadDecodedData` driving the 15-bar level meter ([docs/systems/media-player.md](docs/systems/media-player.md)).
- Lain's animations on the grid decode frame by frame from `LAPKS.BIN` with per-frame transparency masks and
  composite as 16-bit sprites inside the 3D cylinder scene ([docs/systems/clips.md](docs/systems/clips.md),
  [docs/systems/grid.md](docs/systems/grid.md)).
- Both discs save and reload `BISLPS-01603LAINdata` in 28 pages of 128 bytes: a 512-byte Shift-JIS header,
  27-page XOR checksums, and a 4-byte state slice per node (upper half of `flags` plus `unlockedBy`;
  [docs/systems/memory-card.md](docs/systems/memory-card.md)).

## The build

No file of the game or of Sony's development kit is in this repository. The build is stated as tables under
`config/lain/`: the tools by name, version and SHA-256, each part's options, the link order, the kit's headers
by SHA-256 and the executable's SHA-256. `build.sh`, a POSIX shell script generated from those tables, checks your
PsyQ 4.3 kit and retail executable by SHA-256, compiles the game's units and the NITR-BS decoder, links them with
the kit's library archives, and checks the result's SHA-256. Six modules of the controller library, which the
game links in a form the 4.3 kit's archive does not hold, are taken from your executable
(`config/lain/stated.tsv`, 12,432 bytes). [docs/building.md](docs/building.md) gives every step and tool.

### Verifying with `build.sh`

With the PsyQ 4.3 kit and your own copy of the executable (`SLPS_016.03` or `SLPS_016.04`, from either disc):

```
PSYQ_4_3=/path/to/psyq-4.3 SLPS_EXE=/path/to/SLPS_016.03 sh build.sh
```

`PSYQ_4_3` names the kit's root, the directory holding `PSX/INCLUDE`, `PSX/LIB` and the tools. The script
needs only a POSIX shell with its standard utilities and `sha256sum` or `shasum`. Every tool of this build is a Win32 program:
on Windows they run directly (from Git Bash, for one), elsewhere `WIN32_RUNNER` names the command that runs
one. `sh build.sh --help` lists every variable and option. A run that reproduces the retail executable ends
with `Verified 1 executable(s) cleanly.`; any input or result whose SHA-256 differs stops it with an error.

`.github/workflows/verify.yml` publishes the committed objdiff match report under `config/lain/reports/` on
pushes to `master` without compiling in CI and skips cleanly on forks. Local byte-for-byte verification runs
through `sh build.sh`; the period toolchains and retail executable are not in this repository.

## Layout

| Path | Holds |
| --- | --- |
| `src/*.c`, `src/*.s` | The game's own code: 39 C units and 7 data units in assembly, in the original link's order (`config/lain/SLPS.LNK`), each named for what it holds. Where the binary shows an original object's boundaries (small-data addressing, section order), a file holds that object. |
| `src/lib/<library>/` | Sony's Runtime Library, decompiled, one file per module, with each library's `<LIB>.LST` in archive order; the startup (`src/lib/obj/2MBYTE.s`); and the NITR-BS decoder (`src/lib/nitrbs/`), a library of the game's own. |
| `include/` | The game's headers, and the library's headers that the game or several libraries include. |
| `config/lain/` | The build as tables (`tools.tsv`, `flags.tsv`, `builds.tsv`, `libraries.tsv`, `assets.tsv`, `stated.tsv`, `headers.sha256`), the linker command file `SLPS.LNK`, the declared commons order `commons.tsv`, and the match report `reports/SLPS_016.03.json`. |
| `build.sh` | Standalone POSIX build and verification script generated from `config/lain/`. |
| `docs/` | The documents below. |
| `assets/` | Redrawn PC-98 style pixel-art cover; the progress images live on the `pages` branch. |

## Documents

- [Online documentation](https://virtualonno.github.io/lain/): all reference chapters, subsystem guides, and progress figures rendered as a static document.
- [docs/building.md](docs/building.md): period tools, compiler flags, library recipes, link inputs, runtime verification, and `build.sh`.
- [docs/assembly.md](docs/assembly.md): assembly units and data layout constraints.
- [docs/program-map.md](docs/program-map.md): program organisation, memory layout, end-to-end node trace, and subsystem index.
- [docs/formats.md](docs/formats.md): disc file layout and binary formats with the routines that read each.
- [docs/names.md](docs/names.md): original image strings, naming conventions, and program vocabulary.
- [docs/kept-constructs.md](docs/kept-constructs.md): compiler-required constructs retained in source, indexed by file.
- [docs/findings.md](docs/findings.md): unreachable code, unused data, rare events, and verified build quirks.
- [docs/systems/](docs/systems/): fourteen subsystem documents covering the engine and game logic.

## Licence

Original game: **Serial Experiments Lain** © 1998 Pioneer LDC. No original game files are in this repository;
the cover image in `assets/` is redrawn PC-98 style pixel art, not a scan or downsampled photograph of retail
box art.

The material authored here (reconstructed source text, names, comments, documentation, and build
configuration) is licensed under both the Viral Public License ([LICENSE-VPL](LICENSE-VPL)) and the Source
Seppuku License ([LICENSE-SSL](LICENSE-SSL)). That grant covers only what is authored here; the original game
and Sony's PlayStation SDK remain their respective owners'.

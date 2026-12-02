# Names

The executable keeps no symbols, so almost every name in the game's own code was chosen here. A name in this tree
is one of three things:

- **Sony's,** for everything the development kit defines: the library routines and globals as the kit's archive
  objects spell them, and the types, macros and constants of its headers (`GsSPRITE`, `CdlLOC`, `POLY_FT4`).
- **Spelled by the image,** where the executable's own bytes give the name (below).
- **A descriptive name chosen here,** which says what the routine, global, record or field is or does, as far as
  that is known. It makes no claim about what the authors called it. Where all that is known is that nothing
  reads a thing, the name says so: a field `unused`, a global `gUnusedNapkWord1` or `gCdUnreadWord`.

The order of the uninitialized globals in the executable follows the authors' names for them
([building.md](building.md)), but no name of the game's code is recovered from it.

## What the image spells

The executable carries no symbol table or debug records. Only one in-game helper prints a C-like identifier of its
own; the remaining strings are original diagnostic vocabulary, format templates, data names, and library revision
stamps that inform—but do not literally spell—the descriptive names chosen here:

- **Self-printed helper (`PurgeIdle`)**: the inlined clip-player helper (`src/lapks_player.c`) prints its own
  diagnostic string `PurgeIdle\n` (executable file offset `+0x9C0`, loaded `0x800101C0`) via `FntPrint`, and keeps
  that spelling.
- **Diagnostic prefixes and log strings (not recovered C symbol names)**: the heap diagnostics in `src/heap.c`
  begin with `malloc::` and `free::` (`malloc::magic field corrupt`, `free::magic field corrupt(next)`,
  `allocate fault`, `WARNING:This block may be damaged!`), and `src/main.c` prints `1left memory %d` and
  `2left memory %d`. Because LIBC2 already exports `malloc` and `free` (`src/lib/c2/malloc.s`), the tree's
  descriptive names `AllocHeapBlock`, `FreeHeapBlock`, and `GetLeftMemory` are chosen here from that diagnostic
  vocabulary rather than literally spelled by the binary. Likewise `main` passes `d:\usr\tmp\psx.log` (`+0x800`) to
  the empty host-log stub (`OpenHostLog`, `src/host_log.c`), `RenderMenuText` (`src/system_menu.c`) formats
  `Application Version %d.0` (`+0x9EC`), and `src/lapks_player.c` / `src/media_player.c` print `MEMORY TOO FEW`.
- **Speech WAV filename formats**: `BuildSpeechPcm` (`src/speech.c`) formats voice archive entries with `%c.WAV`,
  `%s.WAV`, and the compound templates `%c_%c.WAV` (`+0x222C`) and `%c_%s.WAV` (`+0x2238`). These templates are
  original literal data; the C routine and buffer names in `src/speech.c` are descriptive.
- **The game's data names itself**: every node of `gNodes` (`src/nodes.c`) carries a name the game shows
  (`Cou001`, `Dc1001`, `GaTE01`, ...), the save file is `BISLPS-01603LAINdata`, and the disc's file names
  (`LAPKS.BIN`, `SITEA.BIN`, ...) give the routines and tables that read them their words (`gLapksParts`,
  `gSiteAParts`).
- **Decoder and SDK revision stamps**: the image carries the bitstream decoder stamp `NITR-BS REV1.3` (`+0x3864`)
  and three Sony Runtime Library 4.3 RCS stamps—`$Id: sys.c,v 1.140 1998/01/12 07:52:27 noda Exp yos $` (`+0x29B4`,
  `src/lib/gpu/sys.c`), `$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp yos $` (`+0x318C`, `src/lib/cd/bios.c`),
  and `$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $` (`+0x3474`, `src/lib/etc/intr.c`). These establish
  decoder and SDK provenance ([findings.md](findings.md#runtime-library-43-with-an-interim-4344-libpad-and-unoptimised-nitr-bs-rev13));
  none of them names a game source file (`INIT.c` and `DECODE.s` under `src/lib/nitrbs/` are chosen module names).

## Conventions of the descriptive names

- Routines are `PascalCase`, verb first: `RunGridMenu`, `UnpackNapk`, `LoadSpeechClip`, `PollCdRequest`. A
  routine that runs a screen until it ends is `Run...`; one that does a frame's work is `Update...` or
  `Step...`; one that tests a request is `Poll...`.
- Globals are `g` followed by `PascalCase` (`gNodes`, `gTrackIndex`), every one of the game's 626; file-local
  statics are `s` followed by `PascalCase` (`sCdRequests`, `sHeapArea`), every one of its 59.
- Records are `PascalCase` typedefs (`Node`, `Track`, `DiscFile`, `FilePart`, `CardSaveData`); fields and locals
  are `lowerCamelCase`; constants and macros are `UPPER_SNAKE_CASE` (`CD_REQUEST_COUNT`, `VOICE_NAME_COUNT`,
  `CARD_SAVE_SIGNATURE`).
- An array of the game's own data is named for what it holds, with its format last: `gHorizonTim`,
  `gLabelBandTmd`, `gLargeSphereTmd`. A table of a disc file's parts is `g<File>Parts`.
- A file of `src/` is named for what it holds (`media_player.c`, `memcard.c`, `band_tmd.c`); a file whose
  object holds only images or models no one screen owns is numbered, in the original's object order
  (`tim_data.s`, `tim_data_3.s` to `tim_data_6.s`, `tmd_data_5.c`).
- "previous" is spelled out in every name, never shortened.

## The program's words

The game's own words, as the code uses them. Where a word could be confused with another, both are given.

| Word | Means | Read |
| --- | --- | --- |
| site | One half of the game: Site A is disc 1, Site B disc 2 (`LAIN_1.INF`, `LAIN_2.INF`). Each has its own grid, its own images (`SITEA.BIN`, `SITEB.BIN`) and its own movies. | `EnsureSiteDisc`, `gSiteParts` |
| level | One layer of a site's grid: 22 on Site A and 13 on Site B (`GetGridLevelCount`), each of three rows of eight cells, shown as "Site A level." on screen. Not a floor or a page. | `gGridCells`, `gSiteALevelTim` |
| cell | One place of a level, holding at most one node. | `GridCell`, `gGridCells` |
| node | One of the 716 entries of `gNodes`: its name, four titles, three words, three image parts, its track, its place on the grid and its state. | `Node`, `include/nodes.h` |
| word | One of the 417 strings of `gWords`; a node has up to three (-1 for none). | `gWords`, `RunGridMenu` |
| title | One of the 51 strings of `gTitles`; a node has four, drawn on its caption. | `gTitles`, `SetCellCaption` |
| caption | The plate of titles drawn for the cell under the cursor. | `SetCellCaption`, `DrawCaption` |
| gate | One of the four nodes `GaTE01` to `GaTE04` (kind 8); the system menu's site change is refused until all four are opened. | `RunGateScreen`, `gGatesOpened` |
| upgrade | A step of `gUpgradesApplied`; a node's flags carry an upgrade count compared with it. | `RunUpgradeScreen` |
| track | One of the 736 rows of `gTracks`: a movie or an XA channel. A node's track below 518 plays in the media player and one from 518 to 698 on the voice screen; 699 to 732 are idle media, 733 follows the end roll on the voice screen and 735 is the end roll. | `Track`, `gTrackIndex` |
| media player | The screen that plays a node's track below 518 (`src/media_player.c`): the movie or audio, the word ring, the track images and the Play and Exit controls. | `RunMediaPlayer`, `PlayMediaTrack` |
| voice screen | The screen for tracks 518 to 698 and for 733 after the end roll (`src/voice_screen.c`): it plays the XA track and animates the track image, and below 639 and on 733 it first speaks the player's name with the voice clips. | `RunVoiceScreen` |
| end roll | The closing movie (`MOVIE2/ENDROLL1.STR`), counted in `gEndRollCount` (up to 9,999). | `PlayEndRoll` |
| end roll spheres | The 3D scene of one large and five small spheres on track 733. | `InitEndRollSpheres`, `src/special_scenes.c` |
| movie | A streamed STR video from `MOVIE/` or `MOVIE2/`. Not a clip. | `MovieDecoder`, `src/media_player.c` |
| clip | One animation of `LAPKS.BIN`, masked and decoded a frame at a time. Not a movie. | `src/clip.c`, `ClipSlot` |
| sequence | A batch of one to six clips played back to back. Not music. | `PlaySequenceClips`, `sSequenceSlots` |
| music | One of the two sequences of `SND.BIN`: the grid's and the About screen's. | `gGridMusicSeq`, `gAboutMusicSeq`, `PlayMusic` |
| part | One piece of a disc archive, by its row in the file's part table. | `FilePart`, `src/file_parts.c` |
| speech | PCM built from the voice clips for a romaji string. | `BuildSpeechPcm` |
| kana entry | The screen where the player spells a name in kana, kept in romaji in `gPlayerName`. | `RunKanaEntryMenu` |
| system menu | The menu of Load, About, Site (Change), Save and Exit. | `UpdateSystemMenu`, `RenderMenuText` |
| About screen | The system menu's About item: scrolling images with their own music. | `RunAboutScreen`, `src/about.c` |
| continue prompt | The end-or-continue screen after the end roll. Not the disc change prompt. | `RunContinuePrompt` |
| disc change | The prompt to insert the other site's disc, and the swap of the file table. | `src/disc_change.c` |
| pad event | The code `ReadPadEvent` leaves in `gPadEvent` for a new press: directions 1 to 8, then the shoulder, stick and face buttons. | `ReadPadEvent` |
| MemCard / CardSave | `MemCard...` is the card input and output (after LIBMCRD's prefix); `Card...` is the save block's layout. | `include/card.h`, `src/memcard.c` |
| tpage | A GPU texture page, as LIBGPU's `GetTPage` returns it. Not a level. | `gPlayerTPage` |
| SpriteQuad | The rotatable textured quad record. Not the grid's single orbiting quad effect (`gTexturedQuad`). | `include/sprite_quad.h` |

## Sony's names

- **Library routines and globals** are those the Runtime Library 4.3 objects export, and its static routines
  and data keep the names the objects carry. Static data, inlined helpers and records that no object names, and
  the types, macros and constants the kit's headers do not define, have names chosen here, in the library's
  own style; they are declared in internal headers (`*_int.h`). The kit's headers are included, never
  copied.
- **LIBPAD's** records `PadState` (a controller's state, one per port) and `SerialRegisters` (the controller
  port's registers as LIBPAD reads them) are named here, in `src/lib/libpad/pad_int.h`.
- **NITRBS**, the NITR-BS decoder, is the game's own library and no kit object names it: `UnpackNitrBsFrame`,
  `BuildSignedRunLevelCodes` and its tables are named here.
- **The startup**, `src/lib/obj/2MBYTE.s`, exports the names the kit's `2MBYTE.OBJ` exports
  (`__SN_ENTRY_POINT`, `__main`, `stup0` to `stup2`).

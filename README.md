# zax-launcher

Zax-Launcher.exe, a launcher for the original Zax.exe of "Zax: The Alien Hunter" (Reflexive Entertainment / JoWooD, 2001). It starts Zax.exe from the same folder with Zax-Launcher.dll, which patches the running exe in memory; Zax.exe itself is not modified.

    Zax-Launcher.exe [/Map "Act 1/M1M2/01 Main" [/Spawn "Game Start"] [/Difficulty Normal]]
                     [/LoadMap] [/SkipMovies] [/Cheats] [/DebugLog] [/ShowFPS] [/NetGraphs] [/DebugDraw] [/ShowHidden]
                     [/DrawOutlines] [/AltDirtyDraw] [/NoEntryDraw] [-host | -connect <address>] [-name <player>]
                     [/NoPack Name.RED] [/Fix Name ...] [/LoadDll Name.dll]

- Start directly into a map (no main menu, no intro), at a start point and difficulty of your choice.
- A "Load Map" button in the game menu (Esc) that loads any map under `Levels` (`/LoadMap`).
- The developer switches still present in Zax.exe: debug log, frame rate, network graphs, the AIs' debug drawing, hidden parts, outlines, the developer cheats.
- Leave packs out of a start: every `*.RED` next to Zax.exe (language packs, fix packs, mods) can be unticked on the start window's Packs page, or named with `/NoPack Name.RED` (repeatable). The files themselves are not renamed, moved or changed.
- 29 fixes of bugs of the original game, each off unless asked for (`/Fix Name`, a **Fixes** page in the start window; the seven hardening ones, guards for modded or broken data, together as `/Fix Hardening`): e.g. no crash when the window is closed during a start movie, a shield that lets the damage above its charge through, a Psyonic Wave whose damage area no longer outlives a quick load, the aiming centre and the 3D sound's listener at 800 × 600, the sound channel choice remembered. Which bugs, how each is patched, which could not be done and the evidence from the game: [docs/FIXES.md](docs/FIXES.md).
- Everything is off by default: without switches the game starts as without the launcher (start movies, main menu, no "Load Map" button); `/SkipMovies` is Zax.exe's own switch and is passed on like every other argument.
- Without arguments a start window opens (map, start point, difficulty, resolution, switches, LAN game, packs, fixes; the Fixes page ticks `DPlaySlot100`, the LAN join fix, by default); `/?` or `/help` shows the help.

| | |
|---|---|
| ![The start window: map, start point, difficulty, resolution](docs/images/launcher-start.png) | ![The Developer page with the developer switches still in Zax.exe](docs/images/launcher-developer.png) |
| The start window (`Zax-Launcher.exe` without arguments) | Its Developer page: the developer switches still in Zax.exe |

![The Fixes page: one box per fix of the original's bugs](docs/images/launcher-fixes.png)

*The Fixes page: the fixes of the original's bugs (`/Fix Name`, [docs/FIXES.md](docs/FIXES.md)) in a scrolling list, sorted by label; the hardening fixes in a list of their own behind "Show them".*

![The game menu (Esc) with the "Load Map" button](docs/images/launcher-game-menu.png)

*The game menu (Esc) with the launcher's "Load Map" button (`/LoadMap`).*

### Packs

Zax.exe mounts every `*.RED` in its folder after `DATA.dat`, in name order (as `_stricmp` sorts them), and a later pack replaces the files of an earlier one. The start window's Packs page lists them in that order, all ticked by default (the game as without the launcher); the choice is remembered in `Zax-Launcher.ini` (`[Packs]`, one line per pack). Each unticked pack becomes `/NoPack Name.RED` on the command line, and Zax-Launcher.dll skips exactly those names in the game's own mount loop; everything else, including the order of the remaining packs, stays as the game does it. So, for example, the German edition starts in English with `/NoPack GERMAN.RED`, or a fix pack can be tried and left out again without moving files around. A `/NoPack` name that is no `*.RED` next to Zax.exe (a typing error) leaves nothing out; `Zax-Launcher.log` says so.

![The Packs page: every *.RED next to Zax.exe with a check box, in load order](docs/images/launcher-packs.png)

*The Packs page of the start window.*

The launcher works with the original Zax.exe alone and loads no DLL into it but its own, whatever lies in the game folder. For developers, `/LoadDll Name.dll` (repeatable, at most 4) also loads a DLL that lies next to Zax.exe, after Zax-Launcher.dll; it is the only switch the launcher takes out of the command line. Zax-Launcher.dll overwrites its own switches that carry a value (`/Map`, `/Spawn`, `/Difficulty`, `/NoPack`, `/Fix`) and their values with blanks once it has read them, before Zax.exe runs: Zax.exe looks for its own options (`-connect`, `-host`, `-name`, `/SkipMovies`, …) anywhere in its command line, inside a quoted map name too, so a map named "Re-Connect 2" made it try to join a LAN game. The line keeps its length; `Zax-Launcher.log` shows it as given. For the same reason the start window leaves the `-` out of `-connect`, `-host` and `-name` (every `-` directly before such a word) in the player name and the host address it puts on the command line, so a name like "Bob -connect 10.0.0.9" no longer joins that host. The decompilation (zax-decomp) is a separate repository; its test tools load its `Zax-Reimpl.dll` this way. In that DLL's replay and API log modes `/Cheats` may stay off, with a line in `Zax-Launcher.log`: both replace the same import (`PeekMessageA`). How each switch works in the exe, with addresses and evidence: zax-decomp's `docs/EXE_FINDINGS.md` and `docs/DECOMPILATION.md`.

## Supported editions

The launcher reads the build of the Zax.exe next to it and shows it in the start window's title (and in `Zax-Launcher.log`):

| Zax.exe | Shown as | Support |
|---|---|---|
| Build 1308 without copy protection (German, Russian, the English no-CD exe, the exe of the demo of 2001-08-06) | Zax 1.0 Build 1308 | everything |
| Build 1309 without copy protection (Polish) | Zax 1.1 Build 1309 (Polish) | everything |
| Copy-protected with SecuROM (the German CD's build 1305, the English original 1308, the Spanish and the French 1309) | … (German CD, SecuROM), … (SecuROM), … (Spanish, SecuROM), … (French, SecuROM) | not supported: the launcher shows a message and does not start it |
| Any other (the older demos, the Chinese 1314, …) | unknown Zax.exe | the game starts, but none of the launcher's switches work |

The addresses the launcher patches are those of build 1308; in build 1309 the code from `0x59fc70` on lies 0x10 higher, everything else is the same (zax-decomp's `docs/EXE_FINDINGS.md`, "Build 1308 → 1309"). Before each patch the launcher checks the original bytes and leaves that switch off if they do not match.

## Build

macOS or Linux with [zig](https://ziglang.org) (`brew install zig`): `./build.sh [output dir]` (default `out/`) builds `Zax-Launcher.exe` and `Zax-Launcher.dll` for 32-bit Windows (XP and later), without a C runtime: they need only kernel32, user32, gdi32 and comctl32.

The icon is taken from your own Zax.exe at build time (`ZAX_EXE`, else the Zax.exe next to `ZAX_DATA`; `make_icon.py` needs `pip install -r requirements.txt`); without it the exe gets the default Windows icon. Nothing of the game is part of this repository.

## Install

Copy `Zax-Launcher.exe` and `Zax-Launcher.dll` next to `Zax.exe` of an installed game and start `Zax-Launcher.exe`.

## Licence

MIT (`LICENSE`). This licence covers only the project's own code and documentation. It grants no right to "Zax: The Alien Hunter" itself: the game, its executable, data, texts, names and artwork belong to their rights holders, are not included, and every player brings them from their own copy.

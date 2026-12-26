# hitman2-decomp

A reverse-engineering project for **Hitman 2: Silent Assassin** (PC, 2002), made for modding. It gives you:

- a loader and a hook DLL that let you replace or extend functions of the game from C++, with nothing written into the game's files;
- C++ reimplementations of more than 6,300 of the game's functions, each checked against the original code;
- names, addresses, class layouts, vtables and notes for the engine (IO Interactive's Glacier);
- working example mods, from damage and game speed switches to a complete new weapon.

**You need your own copy of the game.** There are no game files here: no exe, models, sounds, levels or textures.

This is a fan project. It is not affiliated with or endorsed by IO Interactive or any other owner of the Hitman name or games.

## What is in it, and what is not

It works the way OpenMW-style projects start out: the real `hitman2.exe` keeps running, and functions are swapped one at a time.
It is **not** a source port and does not produce a game exe.

| | Functions |
|---|---|
| Reimplemented in C++, in `src/` | about 6,330 |
| Checked privately but left out, because that version is a copy of the game's own assembly | about 5,100 |
| Library or compiler-generated code, not a target | about 3,900 |

The left-out functions are not needed: whatever is not replaced simply runs from your own exe. `data/functions.csv` lists every
function with its address, name, size and state (`cpp`, `not-included`, `library`, `compiler-generated`).

Some of the C++ still uses short pieces of inline assembly where the original depends on a register or x87 detail that C++ cannot express.
Much of it is written against raw offsets rather than named fields. Help with names and structs is very welcome.

How well is it tested? Every included function passed a differential test: the original and the new version are run on the same random
inputs and their results, memory and calls are compared. (About 50 of those tests are not included here, because they share code with functions that
were left out.) The complete private set was also used in real play with no known bugs left.
This smaller public set has had the offline tests only, so please report anything odd.

## Download

You do not have to build anything to use the included mods: get the zip from the
[releases page](https://github.com/Darithos/hitman2-decomp/releases) and follow [Use](#use). You only need to build if you want to write
your own mod or change one.

## The game exe

You need the GOG release of the game, with its `hitman2.exe` **unpacked**. The shipped exe is compressed with UPX. Work on a *copy* of the game
folder and run [UPX](https://upx.github.io/) on the copy: `upx -d hitman2.exe`. The result must be 2,838,528 bytes, SHA-256
`db9360a8d820765d22acfbd1e0adaae91ddfe4013343e6e75dea543ab3d86460`.

Other releases have different code. Every hook compares the bytes at its address first and is skipped if they differ (see `h2re.log`),
so a wrong exe gives you missing features, not random patches.

## Build

You need Visual Studio 2022 with the C++ desktop workload, and CMake 3.24 or newer.

```
cmake -S . -B build -G "Visual Studio 17 2022" -A Win32
cmake --build build --config Release
```

It must be a 32-bit build (`-A Win32`). The first build takes a while: there are over 6,000 source files.

## Use

1. Copy `h2hook.dll` and `h2launch.exe` (from the zip, or from `build\bin\Release`) next to the unpacked `hitman2.exe` in your copy of the game.
2. Copy `h2re.ini` from the zip there too (in the source it is `h2re.sample.ini`; rename it) and turn on what you want.
3. Start the game with `h2launch.exe`. `h2re.log` in the same folder tells you what was hooked.

To remove it, delete those files. Some antivirus programs dislike any program that loads a DLL into another one, which is what the launcher does.

## Example: a pump-action shotgun

Set `Enable=1` under `[pumpgun]`, load a level that contains the SPAS-12, empty your hands and press F9. The mod
(`src/weapons/PumpShotgun.cpp`) adds a second shotgun at run time that pumps after every shot and reloads shell by shell, using only the
model, sounds and animation already in the game.

## Making your own mod

Start with [docs/MODDING.md](docs/MODDING.md). Then:

- [docs/CONFIG.md](docs/CONFIG.md): every switch in `h2re.ini`
- [docs/ENGINE_NOTES.md](docs/ENGINE_NOTES.md): how the engine is put together
- [docs/WEAPON_MODEL.md](docs/WEAPON_MODEL.md), [docs/HIT_MODEL.md](docs/HIT_MODEL.md), [docs/HERO_MODEL.md](docs/HERO_MODEL.md): weapons, bullets, health
- [docs/CLASS_MAP.md](docs/CLASS_MAP.md), [docs/MODULES.md](docs/MODULES.md): the class tree and the original source files
- [docs/SCRIPT_VM_OPCODES.md](docs/SCRIPT_VM_OPCODES.md): the script virtual machine
- [docs/FNLAB.md](docs/FNLAB.md): testing a reimplementation against the original
- `data/console-commands.txt`: the console commands

## Layout

`hook/` the DLL, `launcher/` the launcher, `src/` reimplementations and mods, `include/h2/` helpers, `tests/lab/` the differential
tests, `data/` tables, `tools/` generators and test runners.

## Contributing

Issues and pull requests are welcome. Please never add game files or raw decompiler output, and see the last part of
[docs/MODDING.md](docs/MODDING.md) for how to add a function. Much of the code and notes here was written with the help of AI tools and then
checked by the tests; comments may still refer to private tools or files that are not part of this repository.

## Licence and rights

The original work here is under the [MIT licence](LICENSE). That covers this project's own code and notes only. The game, its code and its
assets belong to their owners. `hook/decomp_table.gen.cpp` and some sources contain the first few bytes of game functions, used only to
recognise the right version of the exe. Rights holders with a concern can open an issue.

[MinHook](https://github.com/TsudaKageyu/minhook) is downloaded by the build and has its own licence.

# Making a mod

A mod is a `.cpp` file somewhere under `src/`. The build picks up every file there; nothing else has to be registered.
(Run the `cmake -S . -B build ...` line again after adding a file if it is not noticed.)

## The basics

`hitman2.exe` always loads at 0x00400000, so an address in these notes, in Ghidra or in `data/functions.csv` is the address in the running game.

Member functions use `__thiscall`: `this` in ECX, arguments on the stack. A replacement is written as `__fastcall` with an unused second
parameter:

```cpp
// src/player/HalfDamage.cpp: 47 takes half damage.
#include "h2/hook.h"

namespace {

void (__thiscall* ApplyDamage_orig)(void*, float) = nullptr;

void __fastcall ApplyDamage_hook(void* self, void* /*edx*/, float amount) {
    h2::Log("hero hit for %g", amount);          // goes to h2re.log
    ApplyDamage_orig(self, amount * 0.5f);       // the original function
}

// The first bytes of the original. If they are not there, the hook is skipped.
const uint8_t kBytes[] = {0xD9, 0x05, 0x14, 0xB6, 0x6A, 0x00, 0x56, 0xD8};

} // namespace

H2_REGISTER_HOOK_CHECKED(0x0051AD90, HalfDamage, ApplyDamage_hook, &ApplyDamage_orig, kBytes);
```

Only one hook can own an address. This one is already used by `src/player/HeroDamage.cpp`, so remove that file or extend it to try the example.

## Helpers in `include/h2/`

| Header | What for |
|---|---|
| `hook.h` | Hook registration, `Log`, `AtStartup`, `AtShutdown` |
| `mem.h` | `rd<T>(obj, offset)`, `wr<T>(obj, offset, value)`: read and write fields. The game's structs are packed. |
| `vcall.h` | `vcall<R>(obj, slot, args...)` for virtual methods; `callThis`, `callStd`, `callCdecl<R>(address, ...)` for functions by address |
| `globals.h` | Read and write the game's global variables |
| `ini.h` | `IniWatch`: notice that `h2re.ini` changed |

`g_pSysInterface`, the pointer at 0x006A8C64, leads to almost everything else; see [ENGINE_NOTES.md](ENGINE_NOTES.md).

## Finding the right function

- `data/functions.csv`: search by name, or by source file in the `module` column.
- `src/`: the comment at the top of each file says what the function does and how it is called.
- `data/classes.json`, `data/vtables_raw.json`: classes with their sizes, methods and vtables. `ZActor_vf339` means slot 339 of `ZActor`.
- `data/layouts.json`, `data/roles.json`: known fields and what some of the `vf` functions do.
- Ghidra or IDA on your own unpacked exe, for the rest.

Get the calling convention and the number of arguments right first. A wrong argument count corrupts the stack and usually crashes later, somewhere else.

## Examples, simplest first

| File | Shows |
|---|---|
| `src/game/TimeScale.cpp` | No hook at all: a small thread that writes one value |
| `src/player/HeroDamage.cpp` | Wrapping a function, live settings |
| `src/weapons/CanPenetrate.cpp`, `ComputeDamageAtDistance.cpp` | Replacing a function completely |
| `src/weapons/PumpShotgun.cpp` | A new weapon: copying a template, new actions, animation slices, sounds, texts and saves |

`PumpShotgun.cpp` is the one to read for new weapons. In short: the game looks weapons up by name in the level's `WeaponsGroup`. When it is
asked for the new name, the mod copies the SPAS-12 template with the engine's own duplicate function and changes the copy. That is why no level
file has to be edited, and also why the level must contain the original weapon.

## Known limits

- New models and animations: there are no tools here yet to write the game's model or animation formats.
- Whatever your mod adds to a save has to be handled again when that save is loaded without, or before, the mod.
- Keep x87 in mind: the game expects the floating-point stack and precision to be left as they were. The build uses `/arch:IA32` for that reason.

## Adding a reimplemented function

1. Write `src/<area>/<Name>.cpp` with a `__fastcall` function `h2::impl::<Name>` that does exactly what the original does.
2. Write `tests/lab/<Name>.cpp`, which compares it with the original ([FNLAB.md](FNLAB.md)).
3. Add a row to `data/workqueue.json` (`ret_imm` is the number of stack bytes the original pops).
4. Put your unpacked exe at `game/hitman2.exe` (ignored by git), `pip install capstone`, run `python -I tools/make_decomp_table.py`, and rebuild.
5. Switch it on in `h2re.ini` and play: `[decomp]`, `Enabled=1`, `<Name>=1`.

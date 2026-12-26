# Function lab

The lab runs single functions of the original exe next to their reimplementation, on the same random inputs, and compares the results.
The game is not started.

## Running it

Put your unpacked exe at `game/hitman2.exe`. Building all 6,000+ tests takes long, so pick the ones you need:

```
cmake -S . -B build_lab -G "Visual Studio 17 2022" -A Win32 -DH2_BUILD_LAB=ON -DH2_LAB_ONLY="ZItem_vf177;ZActor_vf339"
cmake --build build_lab --config Release --target fnlab_host fnlab
cd build_lab\bin\Release
fnlab_host.exe ..\..\..\game\hitman2.exe
```

Leave `H2_LAB_ONLY` empty for all tests. The environment variable `FNLAB_ONLY=004742F0,00474310` restricts a run to some addresses.

`python -I tools/hook_selftest.py` tests the finished `h2hook.dll` in the same way: every hook is really installed over the real bytes and removed
again. It needs a build directory configured with `-DH2_BUILD_TESTS=ON`.

## How it works

`fnlab_host.exe` is linked at 0x00400000 and reserves the game's whole address range. `fnlab.dll` copies your exe's sections over that range,
so original functions sit at their normal addresses and can be called. The exe's imports are not resolved.

## Writing a test

Each `tests/lab/<Name>.cpp` includes the source it checks and registers one or more cases with `LAB_TEST(address, size, name) { ... }`.
The framework is `tests/lab/lab.h`. A typical test builds a block of random bytes as the object, then calls `lab::Both`:

- `lab::Scene` lists the memory to snapshot, restore and compare: objects with `sc.add(p, n)`, game globals with `sc.global(address, n)` and
  `sc.globalPtr(address, block, n)`.
- `MockVT` is a mock vtable: `vt.set(slot, &Mock)` and `lab::putp(obj, 0, vt.slot)`. Every call is logged with its arguments, and the two logs must match.
- `lab::Both(c, sc, seed, [&]{ return original(...); }, [&]{ return mine(...); }, mask)` runs both, and compares the result, the call log, the memory,
  the saved registers and the x87 stack.

Look at `tests/lab/ZItem_vf177.cpp` for a small one.

## Lessons worth knowing

- **Mocks must behave like the real callee.** They must pop the same number of arguments and write as many bytes through an output pointer.
  Otherwise the lab passes and the game crashes.
- **Test every path.** A path that no input reaches is untested, however many cases ran.
- **EAX matters even for `void`.** Some callers use whatever the original left there. A second parameter named `entryEax` receives the caller's EAX
  for functions that return it unchanged.
- **A local whose address is passed on must be as large as in the original**, because the callee may write all of it.
- **Floats:** the original computes on the x87 stack. Reimplementations use `double` and are built with `/arch:IA32`; loading a signalling NaN
  makes it quiet (`h2::x87QuietF32`).
- A function that needs Windows or DirectX calls cannot run here unless the test replaces those imports.

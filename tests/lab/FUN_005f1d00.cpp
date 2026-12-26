// Differential test: FUN_005f1d00 (0x005F1D00) against the original code: LoadLibraryA("openal32.dll") + 70 GetProcAddress lookups into globals.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real APIs never run (no library is loaded). The test patches the IAT dwords 0x0063B040 (LoadLibraryA) and
//   0x0063B088 (GetProcAddress) with logging __stdcall mocks (1 and 2 popped arguments, the APIs' own RET 4 / RET 8) and restores them afterwards.
//   LoadLibraryA mock: logs the name pointer, returns 0 in about 1 case of 4 (the early `xor al,al` exit), else a random non-zero handle.
//   GetProcAddress mock: logs (module, name pointer), returns a random full EAX (its low byte / high bits reach the function's EAX).
//   Globals: 0x006CD140..0x006CD25B (the 70 slots, plus the unused 0x006CD200 between them, one block) and 0x006CD26C (the module handle): randomised, compared afterwards.
//   Between calls the mocks change 0x006CD26C on some cases (like a re-entrant writer would) so the re-read of the global before every later call is checked.
#include "lab.h"
#include "../../src/engine/FUN_005f1d00.cpp"

namespace {
bool g_uth1d00_poke = false;
uint32_t __stdcall uth1d00_LoadLibraryA(const void* name) {
    lab::rec(0x0063B040u, nullptr, name);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (r | 0x10000u);
}
uint32_t __stdcall uth1d00_GetProcAddress(uint32_t module, const void* name) {
    lab::rec(0x0063B088u, nullptr, module, name);
    if (g_uth1d00_poke) h2::gset<uint32_t>(0x006CD26C, lab::ret32());   // the global changes behind the function's back: a missing re-read shows in the log
    return lab::ret32();
}
struct uth1d00_IatPatch {
    uintptr_t slot; uint32_t old;
    uth1d00_IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~uth1d00_IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005F1D00, 1335, FUN_005f1d00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F1D00;
    uth1d00_IatPatch p1(0x0063B040, (void*)&uth1d00_LoadLibraryA);
    uth1d00_IatPatch p2(0x0063B088, (void*)&uth1d00_GetProcAddress);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006CD140, 0x11C);
    sc.global(0x006CD26C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        g_uth1d00_poke = (i % 3) == 1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy); }, [&] { return h2::impl::FUN_005f1d00(dummy, nullptr); });
    }
    g_uth1d00_poke = false;
}

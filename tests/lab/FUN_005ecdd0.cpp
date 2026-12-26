// Differential test: FUN_005ecdd0 (0x005ECDD0): `push [0x006CD068] ; call [0x0063B1CC] ; ret` (KERNEL32!SetEvent through the IAT).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B1CC with a __stdcall mock (one argument, pops 4) that logs
//   the argument (must be the global's value) and returns a random full EAX, and restores the slot afterwards. That checks the slot, the argument, the call and that the API's full EAX is
//   what the function returns; it does NOT check what the real API does. The handle global 0x006CD068 is declared (random per iteration).
#include "lab.h"
#include "../../src/engine/FUN_005ecdd0.cpp"

namespace {
uint32_t __stdcall MockApi(uint32_t h) {
    lab::rec(0x0063B1CCu, nullptr, h);
    return lab::ret32();
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005ECDD0, 13, FUN_005ecdd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ECDD0;
    IatPatch patch(0x0063B1CC, (void*)&MockApi);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006CD068, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy); }, [&] { return h2::impl::FUN_005ecdd0(dummy, nullptr); });
    }
}

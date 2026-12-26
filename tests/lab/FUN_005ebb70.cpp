// Differential test: FUN_005ebb70 (0x005EBB70) against the original code (__thiscall, no argument, plain RET): return ResetEvent([0x006CB054]).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B1D0 (KERNEL32!ResetEvent, in the lab's private copy of the image) with a
//   __stdcall mock that logs the handle argument and returns a random full EAX, and restores the slot afterwards. That checks the IAT slot, the argument (the global's value), the call (not a jump)
//   and that the API's EAX is returned in full; it does NOT check what the real API does. The global 0x006CB054 (a handle value) is declared and randomised.
#include "lab.h"
#include "../../src/engine/FUN_005ebb70.cpp"

namespace {
uint32_t __stdcall MockApi(uint32_t h) {
    lab::rec(0x0063B1D0u, nullptr, h);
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

LAB_TEST(0x005EBB70, 13, FUN_005ebb70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EBB70;
    IatPatch patch(0x0063B1D0, (void*)&MockApi);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006CB054, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy); }, [&] { return h2::impl::FUN_005ebb70(dummy, nullptr); });
    }
}

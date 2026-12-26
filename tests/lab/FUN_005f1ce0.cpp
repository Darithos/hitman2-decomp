// Differential test: FUN_005f1ce0 (0x005F1CE0): `h = [0x006CD26C]; if (h) FreeLibrary(h) (call [0x0063B0D8]); [0x006CD26C] = 0; ret`.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real FreeLibrary never runs: the test patches the IAT dword 0x0063B0D8 (lab's private image copy) with a
//   __stdcall mock (1 argument, pops 4) that logs the handle and returns a random full EAX, and restores it. The global 0x006CD26C is declared (input and output);
//   it is 0 in one case of four (the skip path).
#include "lab.h"
#include "../../src/engine/FUN_005f1ce0.cpp"

namespace {
uint32_t __stdcall M5F1CE0_FreeLibrary(uint32_t h) {
    lab::rec(0x0063B0D8u, nullptr, h);
    return lab::ret32();
}
struct IatPatch5F1CE0 {
    uintptr_t slot; uint32_t old;
    IatPatch5F1CE0(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch5F1CE0() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005F1CE0, 27, FUN_005f1ce0) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x005F1CE0;
    IatPatch5F1CE0 patch(0x0063B0D8, (void*)&M5F1CE0_FreeLibrary);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006CD26C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        if ((i & 3) == 0) sc.setG<uint32_t>(0x006CD26C, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_005f1ce0(); });
    }
}

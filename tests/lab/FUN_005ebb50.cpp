// Differential test: FUN_005ebb50 (0x005EBB50) against the original code (__thiscall, no argument, plain RET): r = WaitForSingleObject([0x006CB054], 0); EAX = ((0 - r) & 0xFFFFFF00) | (r == 0).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B074 (KERNEL32!WaitForSingleObject, in the lab's private copy of the
//   image) with a __stdcall mock that logs (handle, timeout) and returns 0 / 0x102 / 0xFFFFFFFF / 0x80 / random, and restores the slot afterwards. That checks the IAT slot, the two pushed
//   arguments (the global's value and 0), the call (not a jump) and the neg/sbb/inc computation on the full 32-bit result; it does NOT check what the real API does. The global 0x006CB054 (a
//   handle value) is declared and randomised.
#include "lab.h"
#include "../../src/engine/FUN_005ebb50.cpp"

namespace {
uint32_t __stdcall MockWait(uint32_t h, uint32_t ms) {
    lab::rec(0x0063B074u, nullptr, h, ms);
    const uint32_t r = lab::ret32();
    switch (r % 6) {
        case 0: return 0u;
        case 1: return 0x102u;
        case 2: return 0xFFFFFFFFu;
        case 3: return 0x80u;
        case 4: return lab::ret32() & 0xFFu;
        default: return lab::ret32();
    }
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

LAB_TEST(0x005EBB50, 21, FUN_005ebb50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EBB50;
    IatPatch patch(0x0063B074, (void*)&MockWait);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006CB054, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy); }, [&] { return h2::impl::FUN_005ebb50(dummy, nullptr); });
    }
}

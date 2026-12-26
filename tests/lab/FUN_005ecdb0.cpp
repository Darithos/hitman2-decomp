// Differential test: FUN_005ecdb0 (0x005ECDB0): r = WaitForSingleObject([0x006CB058], 0) through the IAT slot 0x0063B074; EAX = (-r & 0xFFFFFF00) | (r == 0).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B074 (in the lab's private copy of the image) with a __stdcall
//   mock (two arguments, pops 8) that logs both arguments (the handle must be the global's value, the timeout 0) and returns 0 (WAIT_OBJECT_0), WAIT_TIMEOUT, WAIT_FAILED, 1 or a
//   random full EAX, and restores the slot afterwards. That checks the slot, the argument order, the call and the neg/sbb/inc arithmetic on the FULL EAX; it does NOT check what the
//   real API does. The handle global 0x006CB058 is declared (random per iteration).
#include "lab.h"
#include "../../src/engine/FUN_005ecdb0.cpp"

namespace {
uint32_t __stdcall MockApi(uint32_t h, uint32_t t) {
    lab::rec(0x0063B074u, nullptr, h, t);
    const uint32_t k = lab::ret32();
    switch (k % 6) {
        case 0: return 0u;
        case 1: return 0x102u;
        case 2: return 0xFFFFFFFFu;
        case 3: return 1u;
        case 4: return 0x80u;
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

LAB_TEST(0x005ECDB0, 21, FUN_005ecdb0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ECDB0;
    IatPatch patch(0x0063B074, (void*)&MockApi);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006CB058, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy); }, [&] { return h2::impl::FUN_005ecdb0(dummy, nullptr); });
    }
}

// Differential test: FUN_005dda50 (0x005DDA50, two stack arguments, RET 8, ECX not read: the original is called through a __stdcall type with garbage in ECX/EDX): count == 0 -> EAX = 0 and nothing is called;
// otherwise a direct TAIL JUMP (site 0x005DDA5F) to 0x005C93B0(p, count*0x1D) (RET 8, mocked with a __stdcall mock logging both arguments and returning a scripted full EAX, which is our EAX).
// The call log and the full EAX are compared; count is 0 in about a third of the cases, small, or random (the product wraps modulo 2^32).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dda50.cpp"

namespace {
uint32_t __stdcall MFree(uint32_t p, uint32_t n) {
    lab::rec(0x005C93B0, nullptr, p, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DDA50, 23, FUN_005dda50) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x005DDA50;
    lab::CallMocks cm;
    cm.mock(0x005C93B0, (void*)&MFree);
    cm.sites({0x005DDA5F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 4000; ++i) {
        const uint32_t p = c.rng.u32();
        uint32_t n;
        switch (c.rng.below(4)) {
            case 0: n = 0; break;
            case 1: n = 1; break;
            case 2: n = c.rng.below(100); break;
            default: n = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p, n); }, [&] { return h2::impl::FUN_005dda50(nullptr, nullptr, p, n); });
    }
}

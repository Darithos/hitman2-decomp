// Differential test: FUN_005d6320 (0x005D6320, RET 4, ECX not read) against the original code. The tail-jump target 0x005C9380 (__stdcall, one argument, RET 4) is mocked at the jmp site (0x005D632F)
// with a logging __stdcall mock returning a random full EAX. a1 is driven through 0 (the early `ret 4`, EAX = 0), 1, small and random values. The mock does not log ECX (the real target
// overwrites it before use). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d6320.cpp"

namespace {
uint32_t __stdcall MAlloc(uint32_t n) {
    lab::rec(0x005C9380, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005D6320, 20, FUN_005d6320) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x005D6320;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&MAlloc);
    cm.sites({0x005D632F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        uint32_t a1;
        switch (c.rng.below(4)) {
            case 0: a1 = 0; break;
            case 1: a1 = 1; break;
            case 2: a1 = c.rng.u32() & 0xFFFF; break;
            default: a1 = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1); }, [&] { return h2::impl::FUN_005d6320(nullptr, nullptr, a1); });
    }
}

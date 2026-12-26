// Differential test: FUN_0050cec0 (0x0050CEC0) against the original code. __thiscall, no stack argument; begin = [this], end = [this+8], n = (end-begin) >> 2 (arithmetic); n == 0 returns EAX = 0,
// else 0x005C93B0(begin, n*4) (mocked at 0x0050CED3: __stdcall, two stack arguments, RET 8) and its result in full EAX. The byte difference is driven through zero, 1..3 (n = 0), -1..-3 (n = -1),
// +-4 and random values, so the shift and the zero test are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0050cec0.cpp"

namespace {
uint32_t __stdcall M5C93B0(uint32_t a, uint32_t b) {
    lab::rec(0x005C93B0, nullptr, a, b);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050CEC0, 25, FUN_0050cec0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050CEC0;
    lab::CallMocks cm;
    cm.mock(0x005C93B0, (void*)&M5C93B0);
    cm.sites({0x0050CED3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const int32_t kDiff[] = {0, 1, 2, 3, -1, -2, -3, 4, -4, 8, -8, 0x7FFFFFFC, (int32_t)0x80000000, 0x40};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) != 0) {
            const uint32_t begin = c.rng.u32();
            const int32_t d = kDiff[c.rng.below(sizeof kDiff / sizeof kDiff[0])];
            lab::put32(self, 0, begin);
            lab::put32(self, 8, begin + (uint32_t)d);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0050cec0(self, nullptr); });
    }
}

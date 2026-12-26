// Differential test: FUN_0041a940 (0x0041A940) against the original code. Both direct callees are mocked (tests/lab/callmock.h):
//   0x005B9470  __thiscall(ecx = the sub-heap [this+0x31+n*4], size), RET 4: returns 0 half of the time (then the original falls back to 0x0041A980), else a random full EAX
//   0x0041A980  __thiscall(this, size), RET 4: random full EAX
//   The mocks log ECX and the argument. Fields +0x49 (overflow, unaligned dword) and +0x45 (count, 0..8) are driven to every combination.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041a940.cpp"

LAB_TEST(0x0041A940, 49, FUN_0041a940) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041A940;
    lab::CallMocks cm;
    cm.mock(0x005B9470, (void*)&lab::MockZ<0x005B9470, uint32_t>::fn);
    cm.mock(0x0041A980, (void*)&lab::MockU32<0x0041A980, uint32_t>::fn);
    cm.sites({0x0041A95B, 0x0041A967});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) lab::put32(self, 0x49, 0);
        else if (c.rng.below(4) == 0) lab::put32(self, 0x49, 1);
        if (c.rng.below(4) == 0) lab::put32(self, 0x45, 0);
        else lab::put32(self, 0x45, 1 + c.rng.below(8));
        const uint32_t size = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, size); }, [&] { return h2::impl::FUN_0041a940(self, nullptr, size); });
    }
}

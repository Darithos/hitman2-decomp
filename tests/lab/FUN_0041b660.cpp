// Differential test: FUN_0041b660 (0x0041B660) against the original code: locked wrapper of 0x0041A980. Virtual slots 57 (lock) and 56 (unlock) are mocked (no stack arguments: the real
//   targets 0x0041BA90 / 0x0041BA80 are plain `ret`), 0x0041A980 (__thiscall, RET 4) is mocked at its call site; the log shows the order lock / allocate / unlock, ECX and the argument;
//   EAX = the allocator's result (random full EAX), not the unlock call's.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041b660.cpp"

LAB_TEST(0x0041B660, 43, FUN_0041b660) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041B660;
    lab::CallMocks cm;
    cm.mock(0x0041A980, (void*)&lab::MockU32<0x0041A980, uint32_t>::fn);
    cm.sites({0x0041B673});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(57, (void*)&lab::MockU32<57>::fn);
    vt.set(56, (void*)&lab::MockU32<56>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t size = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, size); }, [&] { return h2::impl::FUN_0041b660(self, nullptr, size); });
    }
}

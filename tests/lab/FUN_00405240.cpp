// Differential test: FUN_00405240 (0x00405240) against the original code. The notifier 0x004058E0 (__thiscall, RET 8) is mocked (logs ECX, the label address and the FULL 32-bit argument).
// The byte at this+0xF9 equals the low byte of the argument about half of the time (return = the whole argument on that path); the argument has random upper bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00405240.cpp"

LAB_TEST(0x00405240, 32, FUN_00405240) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00405240;
    lab::CallMocks cm;
    cm.mock(0x004058E0, (void*)&lab::MockU32<0x004058E0, uint32_t, uint32_t>::fn);
    cm.sites({0x00405258});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x110];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();
        if (c.rng.coin()) self[0xF9] = (uint8_t)arg;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_00405240(self, nullptr, arg); });
    }
}

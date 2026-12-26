// Differential test: FUN_005e6850 (0x005E6850, __thiscall, no stack args, plain RET). Direct callee 0x005E6620 (thiscall RET 4) mocked; result dead in the original.
// The dword at +0xa is forced to -1 about half of the time. LIMIT: the real 0x005E6620 never runs.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6850.cpp"

LAB_TEST(0x005E6850, 85, FUN_005e6850) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E6850;
    lab::CallMocks cm;
    cm.mock(0x005E6620, (void*)&lab::MockU32<0x005E6620, uint32_t>::fn);
    cm.sites({0x005E687D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) memset(self + 0xa, 0xFF, 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e6850(self, nullptr); });
    }
}

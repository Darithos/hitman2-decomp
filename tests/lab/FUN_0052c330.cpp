// Differential test: FUN_0052c330 (0x0052C330, __thiscall, two stack arguments, RET 8) against the original code. The base constructor 0x00459480 (site 0x0052C33E, __thiscall, RET 8) is mocked
// (logs ECX and both arguments). EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0052c330.cpp"

LAB_TEST(0x0052C330, 76, FUN_0052c330) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0052C330;
    lab::CallMocks cm;
    cm.mock(0x00459480, (void*)&lab::MockU32<0x00459480, uint32_t, uint32_t>::fn);
    cm.sites({0x0052C33E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x600];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_0052c330(self, nullptr, a, b); });
    }
}

// Differential test: FUN_005990e0 (0x005990E0, __thiscall, one stack argument, RET 4) against the original code. The direct call 0x00598FB0 (__thiscall, RET 8, two stack arguments: the
// wrapper's argument, then the constant 1) is mocked and returns a random full EAX; the mock logs ECX and both arguments. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005990e0.cpp"

LAB_TEST(0x005990E0, 15, FUN_005990e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005990E0;
    lab::CallMocks cm;
    cm.mock(0x00598FB0, (void*)&lab::MockU32<0x00598FB0, uint32_t, uint32_t>::fn);
    cm.sites({0x005990E7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005990e0(self, nullptr, a); });
    }
}

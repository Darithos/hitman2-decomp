// Differential test: ZGEOM_vf087 (0x0043E7D0) against the original code. The only call (0x0043E820, __thiscall, RET 8) is mocked: both sides log `this` and both arguments.
// The mock returns a random EAX that the original discards (xor eax,eax): the full EAX must come back as exactly 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf087.cpp"

LAB_TEST(0x0043E7D0, 20, ZGEOM_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043E7D0;
    lab::CallMocks cm;
    cm.mock(0x0043E820, (void*)&lab::MockU32<0x0043E820, uint32_t, uint32_t>::fn);
    cm.sites({0x0043E7DA});                                                       // the `call 0x0043e820` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZGEOM_vf087(self, nullptr, a1, a2); });
    }
}

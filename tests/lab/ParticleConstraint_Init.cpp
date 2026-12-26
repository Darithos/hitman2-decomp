// Differential test: ParticleConstraint_Init (0x004DF0A0, __thiscall, three stack arguments, RET 0xC) against the original code. The callee 0x004DF0C0 (__thiscall, one stack argument,
// RET 4, reads ECX; mocked at the call site 0x004DF0B2) logs ECX and its argument and returns a random full EAX, which must come back unchanged (the original's last call before RET).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ParticleConstraint_Init.cpp"

LAB_TEST(0x004DF0A0, 26, ParticleConstraint_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004DF0A0;
    lab::CallMocks cm;
    cm.mock(0x004DF0C0, (void*)&lab::MockU32<0x004DF0C0, uint32_t>::fn);
    cm.sites({0x004DF0B2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), p = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, p); }, [&] { return h2::impl::ParticleConstraint_Init(self, nullptr, a, b, p); });
    }
}

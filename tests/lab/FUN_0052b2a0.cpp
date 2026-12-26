// Differential test: FUN_0052b2a0 (0x0052B2A0, constructor of ZHM2MovementAction) against the original code. The base constructor 0x0045B040 (__thiscall, two stack arguments, RET 8) is
// mocked: it logs ECX and both arguments (so a swapped or dropped argument shows) and returns a random EAX (dead in the original). EAX = this is compared in full, and the block (vtable,
// the zeroed dwords, the stored argument, the flag byte) after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0052b2a0.cpp"

LAB_TEST(0x0052B2A0, 56, FUN_0052b2a0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0052B2A0;
    lab::CallMocks cm;
    cm.mock(0x0045B040, (void*)&lab::MockU32<0x0045B040, uint32_t, uint32_t>::fn);
    cm.sites({0x0052B2AE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0052b2a0(self, nullptr, a1, a2); });
    }
}

// Differential test: ZLNKOBJ_vf160 (0x0047E320) against the original code. The direct callee 0x006147A0 (thiscall, 4 stack args) is mocked; the log shows the
// callee's `this` (this+0x6C) and the order of its four arguments; the full EAX of the callee is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf160.cpp"

LAB_TEST(0x0047E320, 27, ZLNKOBJ_vf160) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047E320;
    lab::CallMocks cm;
    cm.mock(0x006147A0, (void*)&lab::MockU32<0x006147A0, uint32_t, uint32_t, uint32_t, void*>::fn);   // 4 stack args (a2, a3, a1, this)
    cm.sites({0x0047E333});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);                       // +0x6C is a random value: the mock only logs it
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZLNKOBJ_vf160(self, nullptr, a1, a2, a3); });
    }
}

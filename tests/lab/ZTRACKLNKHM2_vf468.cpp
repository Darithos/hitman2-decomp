// Differential test: ZTRACKLNKHM2_vf468 (0x0050D230) against the original code (RET 8: two stack dwords, the second is never read). Mocks: this.vf009 ([eax+0x24], no stack args, random
// EAX that becomes the second argument of the inner call) and the direct call 0x0050D1F0 (__thiscall(this, arg, v), RET 8, random full EAX that the original returns unchanged).
// EAX is compared in all 32 bits; the call log shows `this`, the argument and the vf009 result in order.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf468.cpp"

LAB_TEST(0x0050D230, 25, ZTRACKLNKHM2_vf468) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050D230;
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    lab::CallMocks cm;
    cm.mock(0x0050D1F0, (void*)&lab::MockU32<0x0050D1F0, uint32_t, uint32_t>::fn);
    cm.sites({0x0050D240});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZTRACKLNKHM2_vf468(self, nullptr, a, b); });
    }
}

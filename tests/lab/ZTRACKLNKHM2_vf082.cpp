// Differential test: ZTRACKLNKHM2_vf082 (0x00509A50) against the original code. Mocks: the direct call 0x00464630 (ZActor_vf082, __thiscall(this), no stack args, random EAX the original
// overwrites) and the virtual slot 61 ([eax+0xF4], 2 stack args: the name pointer and 0; zero about half of the time, otherwise a random non-zero dword that is stored at this+0x40F).
// this+0x40F is zero in about half of the cases (the vcall path) and random otherwise. EAX is compared in all 32 bits: it is the value that ends up at this+0x40F.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf082.cpp"

LAB_TEST(0x00509A50, 61, ZTRACKLNKHM2_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00509A50;
    lab::MockVT vt;
    vt.set(61, (void*)&lab::MockZ<61, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00464630, (void*)&lab::MockU32<0x00464630>::fn);
    cm.sites({0x00509A53});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.coin()) lab::put32(self, 0x40F, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf082(self, nullptr); });
    }
}

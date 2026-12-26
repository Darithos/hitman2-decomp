// Differential test: ZTRACKLNKHM2_vf205 (0x0050B230) against the original code. Mocks: the direct call 0x00483EE0 (ZLNKWHANDS_vf205, __thiscall(this), no stack args, random EAX the original
// overwrites) and the virtual slot 206 ([eax+0x338], 1 stack arg = the name pointer; random full EAX). The call log shows the twelve name pointers in order, the post-state shows every
// result stored at the right offset of `this`, and the final EAX (the last vf206 result) is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf205.cpp"

LAB_TEST(0x0050B230, 262, ZTRACKLNKHM2_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050B230;
    lab::MockVT vt;
    vt.set(206, (void*)&lab::MockU32<206, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00483EE0, (void*)&lab::MockU32<0x00483EE0>::fn);
    cm.sites({0x0050B233});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf205(self, nullptr); });
    }
}

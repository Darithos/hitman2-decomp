// Differential test: ZHitmanActionGeneric_ZHitmanActionGeneric (0x005269A0, constructor, __thiscall, seven stack arguments, RET 0x1C) against the original code. The base constructor 0x00527EC0
// (__thiscall, one stack argument, RET 4) is mocked and touches no memory, so the field stores, the byte store (the 7th argument's low byte) and the vtable store are what the post-state compares.
// EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionGeneric_ZHitmanActionGeneric.cpp"

LAB_TEST(0x005269A0, 67, ZHitmanActionGeneric_ZHitmanActionGeneric) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005269A0;
    lab::CallMocks cm;
    cm.mock(0x00527EC0, (void*)&lab::MockU32<0x00527EC0, uint32_t>::fn);
    cm.sites({0x005269A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2, a3, a4, a5, a6); },
                  [&] { return h2::impl::ZHitmanActionGeneric_ZHitmanActionGeneric(self, nullptr, a0, a1, a2, a3, a4, a5, a6); });
    }
}

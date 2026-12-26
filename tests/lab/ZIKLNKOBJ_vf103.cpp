// Differential test: ZIKLNKOBJ_vf103 (0x004715E0) against the original code. Flag bit 17 of [this+0x137] chooses vf207 (0x33C) or vf208 (0x340) (vcall mocks, logged),
// then a tail jump (two sites, 0x004715FA and 0x0047160A) to 0x0047C5A0 (mocked: logs ECX, scripted full EAX). Compared: EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf103.cpp"

LAB_TEST(0x004715E0, 47, ZIKLNKOBJ_vf103) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004715E0;
    lab::MockVT vt;
    vt.set(207, (void*)&lab::MockU32<207>::fn);
    vt.set(208, (void*)&lab::MockU32<208>::fn);
    lab::CallMocks cm;
    cm.mock(0x0047C5A0, (void*)&lab::MockU32<0x0047C5A0>::fn);
    cm.sites({0x004715FA, 0x0047160A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.below(4);
        uint32_t f = c.rng.u32();
        f = (k == 0) ? (f | 0x20000u) : (k == 1) ? (f & ~0x20000u) : (k == 2) ? 0x20000u : 0u;       // bit 17 set / clear (alone and among other bits)
        lab::put32(self, 0x137, f);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf103(self, nullptr); });
    }
}

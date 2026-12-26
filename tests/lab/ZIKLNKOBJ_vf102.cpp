// Differential test: ZIKLNKOBJ_vf102 (0x004715C0) against the original code. Saves [this+0x105] into [this+0x137], clears bit 17 of [this+0x105], then tail jumps to
// 0x0047C560 (mocked: logs ECX, scripted full EAX). Compared: EAX, call log, every byte of the object afterwards.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf102.cpp"

LAB_TEST(0x004715C0, 28, ZIKLNKOBJ_vf102) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004715C0;
    lab::CallMocks cm;
    cm.mock(0x0047C560, (void*)&lab::MockU32<0x0047C560>::fn);
    cm.sites({0x004715D7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.below(5);
        const uint32_t f = (k == 0) ? 0u : (k == 1) ? 0xFFFFFFFFu : (k == 2) ? 0x00020000u : (k == 3) ? 0xFFFDFFFFu : c.rng.u32();
        lab::put32(self, 0x105, f);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf102(self, nullptr); });
    }
}

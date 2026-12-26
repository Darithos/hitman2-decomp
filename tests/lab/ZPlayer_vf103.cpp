// Differential test: ZPlayer_vf103 (0x0045C080) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object, the ECX of 0x00424330).
// The original is called through lab::EaxThunk with a random entry EAX (the early exit returns the caller's EAX). Direct calls 0x004715E0 (no args) and 0x00424330 (1 arg, returns a mock object
// or null) are mocked; this has a mock vtable (slots 131, 210, 355 (2 pointer args, full EAX result)), the object from 0x00424330 has slot 39 (2 pointer args). The countdown at this+0xB2A
// (unaligned) is 1 (reaches zero) in most cases, else random / 0 (wraps to 0xFFFFFFFF); the reference at this+0xADA is zero in a third of the cases.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf103.cpp"

LAB_TEST(0x0045C080, 135, ZPlayer_vf103) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0045C080);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t objA[0x40];
    lab::g_retPtrs.assign({(void*)objA, (void*)nullptr, (void*)objA});
    lab::CallMocks cm;
    cm.mock(0x004715E0, (void*)&lab::MockU32<0x004715E0>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0045C08B, 0x0045C0BA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, objVt;
    vt.set(131, (void*)&lab::MockU32<131>::fn);
    vt.set(210, (void*)&lab::MockU32<210>::fn);
    vt.set(355, (void*)&lab::MockU32<355, const void*, const void*>::fn);
    objVt.set(39, (void*)&lab::MockU32<39, const void*, const void*>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(objA, 0, objVt.slot);
        const uint32_t pick = c.rng.below(8);
        lab::put32(self, 0xB2A, pick < 5 ? 1u : pick == 5 ? 0u : c.rng.u32());     // 1 -> 0: the main path; 0 wraps to 0xFFFFFFFF; random: non-zero (or 1 by chance)
        if (c.rng.below(3) == 0) lab::put32(self, 0xADA, 0u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf103(self, k); });
    }
    lab::g_retPtrs.clear();
}

// Differential test: FUN_004cc1f0 (0x004CC1F0, __thiscall, three stack arguments a1, a2, key, RET 0xC) against the original code. Direct calls, all mocked:
//  * 0x00424330 (GeomRefToPtr, __thiscall on the engine object [[g_pSysInterface]+0x98], ONE stack argument = key, RET 4, result dead): MockU32;
//  * 0x004CC1A0 (__thiscall on this, ONE stack argument = key, RET 4): zero about half of the time (the early exit), else a non-zero element value;
//  * 0x004CC240 (two stack arguments (a2, r), RET 8; ECX = this is loaded by the caller and ignored by the callee): returns the mock geometry object `geo` (non-null: the original dereferences it);
//  * virtual slot 32 of that object (two stack arguments (a1, a2), RET 8, result dead): MockU32 on the object's mock vtable.
// EAX compared in full: 0 on the early exit, else the object pointer. g_pSysInterface comes from the ready-made fixture (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004cc1f0.cpp"

LAB_TEST(0x004CC1F0, 80, FUN_004cc1f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004CC1F0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x004CC1A0, (void*)&lab::MockZ<0x004CC1A0, uint32_t>::fn);
    cm.mock(0x004CC240, (void*)&lab::MockPtr<0x004CC240, uint32_t, uint32_t>::fn);
    cm.sites({0x004CC204, 0x004CC20C, 0x004CC222});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t geo[0x40];
    lab::MockVT vt;
    vt.set(32, (void*)&lab::MockU32<32, uint32_t, uint32_t>::fn);          // slot 32 = byte offset 0x80: two stack arguments (RET 8)
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(geo);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geo, sizeof geo);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geo, sizeof geo);
        lab::putp(geo, 0, vt.slot);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, key); }, [&] { return h2::impl::FUN_004cc1f0(self, nullptr, a1, a2, key); });
    }
}

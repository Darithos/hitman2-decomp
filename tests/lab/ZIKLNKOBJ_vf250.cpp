// Differential test: ZIKLNKOBJ_vf250 (0x00471F60) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose dword at +0x189C is tested (zero / non-zero); the argument is
// null / non-null. `this` has a vtable with slot 9 (no stack args: its result becomes ECX of the next call, so it is logged there) and 0x00441320 is mocked (__thiscall, 6 stack args, full EAX: this
// is the value returned). The paths returning 0 are both driven.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZIKLNKOBJ_vf250.cpp"

LAB_TEST(0x00471F60, 58, ZIKLNKOBJ_vf250) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00471F60;
    lab::CallMocks cm;
    cm.mock(0x00441320, (void*)&lab::MockU32<0x00441320, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, 6 stack args (RET 24), full EAX
    cm.sites({0x00471F8D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t argBlk[0x20];
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);                                     // __thiscall, no stack args; its result is the ECX of the 0x00441320 call
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(argBlk, sizeof argBlk);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, argBlk, sizeof argBlk);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t m = c.rng.below(4);
        lab::put32(sys.blk, 0x189C, m == 0 ? 0u : (m == 1 ? 1u : c.rng.u32() | 0x100u));      // 0 / 1 / random (a non-zero DWORD, also with the low byte zero)
        void* const arg = c.rng.below(4) == 0 ? nullptr : (void*)argBlk;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZIKLNKOBJ_vf250(self, nullptr, arg); });
    }
}

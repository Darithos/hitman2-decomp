// Differential test: FUN_004d0770 (0x004D0770) against the original code. Global fixture: g_pSysInterface (0x006A8C64) points at a mock block whose +0x98 holds the engine object (only passed as
// ECX). Two callees are mocked at their call sites: 0x00424310 (__thiscall, one stack argument = the dword at this-4, 0x004D0783) and 0x004CE6A0 (__thiscall, RET 8: a1 and the first result,
// 0x004D0790). `this` is an interior pointer (outer + 0x72) so that this-4 is read from the block. EAX = the last callee's result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d0770.cpp"

LAB_TEST(0x004D0770, 41, FUN_004d0770) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D0770;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004CE6A0, (void*)&lab::MockU32<0x004CE6A0, uint32_t, uint32_t>::fn);
    cm.sites({0x004D0783, 0x004D0790});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        sys.fill(c.rng);
        void* const self = blk + 0x72;
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_004d0770(self, nullptr, a1); });
    }
}

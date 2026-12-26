// Differential test: FUN_004619e0 (0x004619E0, __thiscall(arg record), RET 4) against the original code. Direct call 0x00424330 (__thiscall on the engine object [g_pSysInterface+0x98], one
// stack argument, RET 4) is mocked at both sites (0x004619F7, 0x00461A0B): scripted full-EAX result, the second result is stored at this+0x20. Global g_pSysInterface 0x006A8C64 is the lab::SysIf
// pointer fixture; in a quarter of the cases `this` is placed INSIDE the sysif block (this = blk+0xC) so that this+0x2C == sys+0x38 and the alias path (no copy, EAX = sys+0x38) runs.
// EAX compared in full (arg[0] on the copy path, the sys+0x38 address on the alias path).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004619e0.cpp"

LAB_TEST(0x004619E0, 102, FUN_004619e0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, const void*);       // ECX = this, EDX unused, one stack argument
    const Fn original = (Fn)(uintptr_t)0x004619E0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004619F7, 0x00461A0B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t selfBlk[0x80];
    alignas(16) uint8_t arg[0x10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(arg, sizeof arg);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, arg, sizeof arg);
        sys.fill(c.rng);
        uint8_t* self = selfBlk;
        if (c.rng.below(4) == 0) self = sys.blk + 0xC;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, nullptr, arg); },
                  [&] { return h2::impl::FUN_004619e0(self, nullptr, arg); });
    }
}

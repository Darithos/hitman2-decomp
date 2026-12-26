// Differential test: ZHM2ScopeCamera_InitData (0x004EF960): __thiscall, no stack argument, plain RET; EAX = this+0x19A compared in full.
// Fixtures: this (0x1C0 bytes, random), g_pSysInterface (lab::SysIf; [+0x98] = the engine block handed to 0x004206E0 as ECX), inp = the object at [sys+0x1704] (mock vtable:
// slot 3 with three arguments, slot 27 with one). Direct mock: 0x004206E0 (__thiscall RET 16: logs ECX and its four arguments, returns a random dword whose low word is stored).
// The self-assignment guard's equal case (this+0x19A == the original's stack local) cannot happen for a real object and is not driven (its jcc executes, every instruction is
// covered).
#include "lab.h"
#include "sysif.h"
#include "callmock.h"
#include "../../src/engine/ZHM2ScopeCamera_InitData.cpp"

LAB_TEST(0x004EF960, 859, ZHM2ScopeCamera_InitData) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EF960;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004EF980, 0x004EF9A9, 0x004EF9D2, 0x004EF9FA, 0x004EFA23, 0x004EFA4C, 0x004EFA74, 0x004EFA9D, 0x004EFAC6, 0x004EFAEE,
              0x004EFB17, 0x004EFB40, 0x004EFB68, 0x004EFB91, 0x004EFBBA, 0x004EFBE2, 0x004EFC0B, 0x004EFC34});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::MockVT vtInp;
    vtInp.set(3, (void*)&lab::MockU32<3, uint32_t, uint32_t, uint32_t>::fn);
    vtInp.set(27, (void*)&lab::MockU32<27, uint32_t>::fn);
    alignas(16) static uint8_t self[0x1C0];
    alignas(16) static uint8_t inp[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inp, sizeof inp);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inp, sizeof inp);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x1704, inp);
        lab::putp(inp, 0, vtInp.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZHM2ScopeCamera_InitData(self, nullptr); });
    }
}

// Differential test: FUN_0049f9d0 (0x0049F9D0, __thiscall, two stack arguments (first unused, second = the DBREAD), RET 8) against the original code. Direct callees (mocked on the reader's ECX):
// 0x005C1630 (string pointer, random full EAX), 0x005C1430 (twice, int), 0x005C1530 (twice, AX stored), 0x005C1330 (int), and 0x004206E0 (RET 0x10, sites 0x0049FA57: random full EAX that reaches the
// function's EAX). Virtual: slot 0 of the object at [[g_pSysInterface+0x98]+0xAE0] (2 stack args, RET 8): a NAKED pass-through mock that returns its entry EAX unchanged (= the string
// pointer) / with only AL replaced / random, so a missing preload fails. g_pSysInterface = lab::SysIf with that object placed at engine+0xAE0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049f9d0.cpp"

namespace {
uint32_t __cdecl syc_f9d0_H0(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(0, self, a, b);
    lab::rec(0xEA0, nullptr, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void syc_f9d0_M0() { __asm { push dword ptr [esp + 8]
                                               push dword ptr [esp + 8]
                                               push ecx
                                               push eax
                                               call syc_f9d0_H0
                                               add  esp, 16
                                               ret  8 } }
} // namespace

LAB_TEST(0x0049F9D0, 159, FUN_0049f9d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0049F9D0;
    lab::CallMocks cm;
    cm.mock(0x005C1630, (void*)&lab::MockU32<0x005C1630>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockU32<0x005C1330>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0049F9DA, 0x0049FA00, 0x0049FA0A, 0x0049FA18, 0x0049FA25, 0x0049FA33, 0x0049FA57});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t rdr[0x40];
    alignas(16) uint8_t owner[0x40];
    lab::MockVT ovt;
    ovt.set(0, (void*)&syc_f9d0_M0);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rdr, sizeof rdr);
    sc.add(owner, sizeof owner);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rdr, sizeof rdr);
        lab::fill(c.rng, owner, sizeof owner);
        sys.fill(c.rng);
        lab::putp(owner, 0, ovt.slot);
        lab::putp(sys.engine, 0xAE0, owner);
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused, rdr); }, [&] { return h2::impl::FUN_0049f9d0(self, nullptr, unused, rdr); });
    }
}

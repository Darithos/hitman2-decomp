// Differential test: FUN_00596f40 (0x00596F40, __thiscall(stream), RET 4) against the original code. Direct callees mocked (thiscall, ECX = stream, ONE stack argument, RET 4, random EAX):
// 0x0042BDC0 (dword), 0x0042BE80 (vector pointer), 0x0042BE00 (byte); 0x00424310 (thiscall, ECX = [g_pSysInterface+0x98], one stack arg, random EAX). Stream slot 4 (two stack args) via MockVT.
// g_pSysInterface = lab::SysIf. EAX compared in full ((last W32 EAX & ~0xFF) | 1).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00596f40.cpp"

LAB_TEST(0x00596F40, 324, FUN_00596f40) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00596F40;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00596F4E, 0x00596F59, 0x00596F64, 0x00596F6F, 0x00596F7A, 0x00596F85, 0x00596F90, 0x00596F9B, 0x00596FA8, 0x00596FB3, 0x00596FD8, 0x00596FE3,
              0x00596FF0, 0x00596FFB, 0x00597008, 0x0059701D, 0x00597025, 0x00597039, 0x00597041, 0x0059704C, 0x00597057, 0x00597062, 0x0059706D, 0x00597078});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], stream[0x20];
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockU32<4, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, stream); }, [&] { return h2::impl::FUN_00596f40(self, nullptr, stream); });
    }
}

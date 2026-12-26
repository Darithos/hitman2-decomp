// Differential test: ZMoveOnSpline_vf177 (0x00592AF0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): the original reads it only for a dead `mov ecx,[eax+0x98]`
// (the callee ignores ECX), the callees are mocked. The argument `ref` is zero in 1/4 of the cases (EAX = 0 return). Direct calls mocked: 0x004242C0 (__stdcall, 1 stack arg; returns an object or null),
// 0x00454440 (__thiscall, no stack args), 0x00454420 (__cdecl, 1 stack arg, full random result = the original's EAX). EAX is compared in full (0 on the two early exits).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf177.cpp"

namespace {
uint32_t __stdcall Mock4242C0(uint32_t a) {
    lab::rec(0x004242C0, nullptr, a);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __cdecl Mock454420(uint32_t a) {
    lab::rec(0x00454420, nullptr, a);
    return lab::ret32();
}
}

LAB_TEST(0x00592AF0, 52, ZMoveOnSpline_vf177) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                    // RET 4
    const Fn original = (Fn)0x00592AF0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::g_retPtrs.assign({(void*)obj, (void*)nullptr});
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&Mock4242C0);
    cm.mock(0x00454440, (void*)&lab::MockU32<0x00454440>::fn);
    cm.mock(0x00454420, (void*)&Mock454420);
    cm.sites({0x00592B05, 0x00592B12, 0x00592B18});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        const uint32_t ref = c.rng.below(4) == 0 ? 0u : (c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZMoveOnSpline_vf177(self, nullptr, ref); });
    }
    lab::g_retPtrs.clear();
}

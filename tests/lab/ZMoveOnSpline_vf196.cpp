// Differential test: ZMoveOnSpline_vf196 (0x00593410) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): the original reads it only for dead
// `mov ecx,[eax+0x98]` loads (the callee ignores ECX). The two references (this+0x17B, this+0x183) are zero in 1/4 of the cases each; direct call 0x004242C0 (__stdcall, 1 stack arg) is mocked
// (returns one of two object blocks or null); __ftol (0x005A145C) is NOT mocked (both sides run the real code: truncating FISTP, low dword). The float at sub+0x24 (the object at this+0x5C)
// and the multipliers at this+0x18B / this+0x193 (unaligned) take special values (zeros, NaNs, infinities, denormals, huge: the 64-bit FISTP result's low dword) as well as moderate numbers,
// so the sums, the stores to e+0x58 / e+0x5C and EAX (= the last sum, or 0 on the early exits) are compared. The x87 TOP field and exception flags after the call are compared too.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf196.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }
uint32_t __stdcall Mock4242C0(uint32_t a) {
    lab::rec(0x004242C0, nullptr, a);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t someFloat(lab::Rng& r) {
    if (r.below(3) == 0) return lab::specialF32(r);
    float f = r.f(-1.0e4f, 1.0e4f);
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
}

LAB_TEST(0x00593410, 149, ZMoveOnSpline_vf196) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00593410;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t sub[0x80];
    alignas(16) uint8_t o1[0x80];
    alignas(16) uint8_t o2[0x80];
    lab::g_retPtrs.assign({(void*)o1, (void*)o2, (void*)o1, (void*)o2, (void*)nullptr});
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&Mock4242C0);
    cm.sites({0x0059342A, 0x00593471});                                  // 0x00593441 / 0x00593488 (__ftol) stay real
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        sys.fill(c.rng);
        lab::putp(self, 0x5C, sub);
        lab::put32(sub, 0x24, someFloat(c.rng));
        lab::put32(self, 0x18B, someFloat(c.rng));
        lab::put32(self, 0x193, someFloat(c.rng));
        if (c.rng.below(4) == 0) lab::put32(self, 0x17B, 0u);
        if (c.rng.below(4) == 0) lab::put32(self, 0x183, 0u);
        Fnclex();
        uint32_t swO = 0, swM = 0;
        c.eq32(FpuSw() & 0x3800, 0, "x87 TOP before");
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZMoveOnSpline_vf196(self, nullptr); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
    lab::g_retPtrs.clear();
}

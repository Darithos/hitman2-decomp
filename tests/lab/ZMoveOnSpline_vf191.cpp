// Differential test: ZMoveOnSpline_vf191 (0x005932F0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): the original reads it only for a dead
// `mov ecx,[edx+0x98]` (the callee ignores ECX). `this` has a mock vtable with slot 176 (1 stack arg = this+0x17F, full random result: stored at this+0x183 and passed to the direct call).
// Direct call 0x004242C0 (__stdcall, 1 stack arg) is mocked: returns an object block or null (1/4). The float at obj+0x7C takes the compare constant [0x0063B7F0] exactly (the only branch that
// stores 1.0f / 2.0f), values just above / below it, zeros, NaNs (quiet and signalling), infinities, denormals, random bits. The x87 TOP field and exception flags after the call are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf191.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }
uint32_t __stdcall Mock4242C0(uint32_t a) {
    lab::rec(0x004242C0, nullptr, a);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
}

LAB_TEST(0x005932F0, 115, ZMoveOnSpline_vf191) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005932F0;
    const uint32_t kCmp = *(const uint32_t*)0x0063B7F0;           // .rdata constant (real in the lab)
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t obj[0x100];
    lab::g_retPtrs.assign({(void*)obj, (void*)obj, (void*)obj, (void*)nullptr});
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&Mock4242C0);
    cm.sites({0x00593317});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt;
    selfVt.set(176, (void*)&lab::MockU32<176, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        uint32_t f;
        switch (c.rng.below(6)) {
            case 0: case 1: f = kCmp; break;
            case 2: f = kCmp + 1u; break;
            case 3: f = kCmp - 1u; break;
            default: f = lab::specialF32(c.rng); break;
        }
        lab::put32(obj, 0x7C, f);
        Fnclex();
        uint32_t swO = 0, swM = 0;
        c.eq32(FpuSw() & 0x3800, 0, "x87 TOP before");
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZMoveOnSpline_vf191(self, nullptr); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
    lab::g_retPtrs.clear();
}

// Differential test: ZScrollbar_vf193 (0x004BFF30) against the original code. EAX is compared in all 32 bits: (the caller's EAX & ~0xFF) when this+0xC8 is 0 (supplied through
// lab::EaxThunk), otherwise (the slot-176 result & ~0xFF) | 1. The x87 part (FILD/FADD/FCOMPP clamp, FDIVR/FMUL) is compared through the float array it writes and through the arguments the
// mocks log, at whatever precision control the run uses (FNLAB_PC=24/53/64).
//
// The object: +8 = pointer P (floats at +0x24 + 4*i), +0xA4 = axis i (0 or 1: it also indexes the original's 8-byte local array), +0xB4/+0xB8/+0xBC floats, +0xC0 int, +0xC8 flag byte.
// The float array F (the argument) is a separate block, or aliases this+0xB4 / this+0xB8 (the original reads F[1] and this+0xBC after it stored through F: order matters).
// Mocks: 0x005C3B70 (ECX = the 8-byte stack local, EDX = F, one stack arg = this+0xB4): logs F and the arg, writes two scripted dwords through ECX (a stack address: not logged); slot 206 of
// this (1 arg = loc[i]): MockU32; slot 170 (no args) -> the window X; 0x00424310 MockU32; X's slot 176 (ZWINDOWS_vf176: 4 stack args 0x80000, ref, float bits, 0): MockU32, random full EAX.
// 0x004BE970 (`*ecx = [esp+4]`) is NOT mocked: it writes the 4-byte stack slots for both sides.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZScrollbar_vf193.cpp"

namespace {
uint8_t* g_X = nullptr;
uint32_t __fastcall M5C3B70(void* loc, void* f, void* arg) {
    lab::rec(0x005C3B70, f, arg);
    uint32_t* p = static_cast<uint32_t*>(loc);
    p[0] = lab::ret32();
    p[1] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M170(void* self, void*) {
    lab::rec(170, self);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_X;
}
}

LAB_TEST(0x004BFF30, 267, ZScrollbar_vf193) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004BFF30);
    const Fn original = th.as<Fn>();
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x005C3B70, (void*)&M5C3B70);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, U>::fn);
    cm.sites({0x004BFFAE, 0x004C0015});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t P[0x80];
    alignas(16) uint8_t F[0x20];
    alignas(16) uint8_t X[0x40];
    g_X = X;
    lab::MockVT vt, vtX;
    vt.set(206, (void*)&lab::MockU32<206, U>::fn);
    vt.set(170, (void*)&M170);
    vtX.set(176, (void*)&lab::MockU32<176, U, U, U, U>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(P, sizeof P);
    sc.add(F, sizeof F);
    sc.add(X, sizeof X);
    sys.declare(sc);
    for (int it = 0; it < 12000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, F, sizeof F);
        lab::fill(c.rng, X, sizeof X);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(X, 0, vtX.slot);
        lab::putp(self, 8, P);
        const uint32_t idx = (uint32_t)(it & 1);
        lab::put32(self, 0xA4, idx);
        self[0xC8] = (c.rng.below(5) == 0) ? 0 : (uint8_t)(c.rng.u32() | 1);
        const int32_t c0 = (c.rng.below(8) == 0) ? (int32_t)c.rng.u32() : (int32_t)c.rng.below(21) - 10;
        lab::put32(self, 0xC0, (uint32_t)c0);
        const uint32_t pbits = (c.rng.below(6) == 0) ? lab::specialF32(c.rng) : [&] { float f = c.rng.f(-20.0f, 20.0f); uint32_t b; memcpy(&b, &f, 4); return b; }();
        lab::put32(P, 0x24 + 4 * idx, pbits);
        float pf; memcpy(&pf, &pbits, 4);
        const double sum = (double)c0 + (double)pf;
        float fv;
        switch (c.rng.below(8)) {
            case 0: fv = (float)(sum - 2.0); break;
            case 1: fv = (float)(sum + 2.0); break;
            case 2: fv = (float)sum; break;
            case 3: { const uint32_t b = lab::specialF32(c.rng); memcpy(&fv, &b, 4); break; }
            case 4: fv = pf; break;
            case 5: fv = pf - 1.0f; break;
            case 6: fv = pf + 1.0f; break;
            default: fv = c.rng.f(-30.0f, 30.0f); break;
        }
        uint8_t* fp;
        switch (c.rng.below(5)) {                                    // separate block / aliases of this+0xB4 and this+0xB8
            case 0: fp = self + 0xB4; break;
            case 1: fp = self + 0xB8; break;
            default: fp = F; break;
        }
        lab::putF(fp, 4 * idx, fv);
        const uint32_t k = c.rng.u32();
        th.set(k);
        float* const pt = reinterpret_cast<float*>(fp);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pt); }, [&] { return h2::impl::ZScrollbar_vf193(self, k, pt); });
    }
    g_X = nullptr;
}

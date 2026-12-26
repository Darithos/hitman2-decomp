// Differential test: ZMoveOnSpline_vf200 (0x00593520) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the dword at +0x38 is the signed limit compared with the
// __ftol result: random, or close to the product so that "equal", "one below" and "one above" are all driven). The list object at this+0xE6 has a mock vtable: slot 5 (no args; clears this+0xE6
// in some cases, the re-read must then see null), slot 18 (iterator buffer pointer: fills the 12 bytes), slot 21 (iterator buffer pointer: logs the 12 bytes it finds, writes new ones, returns one of
// three element blocks or null). The element floats (+4) take special values (zeros, NaNs, infinities, denormals, huge) as well as moderate numbers; the stores to e+4 and EAX (= e->0 or 0) are compared,
// and so are the x87 TOP field and exception flags afterwards. __ftol (0x005A145C) is NOT mocked (both sides run the real code).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf200.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }
uint8_t* g_self = nullptr;
uint32_t __fastcall M5(void* self, void*) {
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(g_self, 0xE6, 0u);               // this+0xE6 becomes null: the original re-reads it
    return lab::ret32();
}
uint32_t __fastcall M18(void* self, void*, void* it) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) lab::put32(it, 4 * i, lab::ret32());
    return lab::ret32();
}
void* __fastcall M21(void* self, void*, void* it) {
    lab::rec(21, self, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    for (int i = 0; i < 3; ++i) lab::put32(it, 4 * i, lab::ret32());
    return lab::retPtr();
}
uint32_t someFloat(lab::Rng& r) {
    if (r.below(4) == 0) return lab::specialF32(r);
    float f = r.f(-1.0e3f, 1.0e3f);
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
}

LAB_TEST(0x00593520, 153, ZMoveOnSpline_vf200) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00593520;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t lst[0x40];
    alignas(16) uint8_t e1[0x40];
    alignas(16) uint8_t e2[0x40];
    alignas(16) uint8_t e3[0x40];
    lab::g_retPtrs.assign({(void*)e1, (void*)e2, (void*)e3, (void*)nullptr});
    lab::MockVT lstVt;
    lstVt.set(5, (void*)&M5);
    lstVt.set(18, (void*)&M18);
    lstVt.set(21, (void*)&M21);
    g_self = self;
    const float k1 = h2::g<float>(0x0063BC20);                     // .rdata constants (real values in the lab)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lst, sizeof lst);
    sc.add(e1, sizeof e1);
    sc.add(e2, sizeof e2);
    sc.add(e3, sizeof e3);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, e1, sizeof e1);
        lab::fill(c.rng, e2, sizeof e2);
        lab::fill(c.rng, e3, sizeof e3);
        sys.fill(c.rng);
        lab::putp(self, 0xE6, lst);
        lab::putp(lst, 0, lstVt.slot);
        lab::put32(e1, 4, someFloat(c.rng));
        lab::put32(e2, 4, someFloat(c.rng));
        lab::put32(e3, 4, someFloat(c.rng));
        // the limit: random, small, or around the product of the first element's float with the constant
        uint32_t fb = lab::get32(e1, 4);
        float f1;
        memcpy(&f1, &fb, 4);
        const double prod = (double)f1 * (double)k1;
        int32_t lim = (int32_t)lab::get32(sys.blk, 0x38);
        switch (c.rng.below(5)) {
            case 0: lim = (int32_t)(c.rng.u32() % 20000u) - 10000; break;
            case 1: if (prod > -2.0e9 && prod < 2.0e9) lim = (int32_t)prod + (int32_t)c.rng.below(3) - 1; break;
            case 2: lim = (int32_t)0x80000000u; break;
            case 3: lim = 0x7FFFFFFF; break;
            default: break;
        }
        lab::put32(sys.blk, 0x38, (uint32_t)lim);
        Fnclex();
        uint32_t swO = 0, swM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZMoveOnSpline_vf200(self, nullptr); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
    lab::g_retPtrs.clear();
    g_self = nullptr;
}

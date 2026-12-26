// Differential test: ZHITMAN2_vf377 (0x0051FAD0) against the original code. Lab v2 (tests/lab/callmock.h + a vtable mock):
//  * 0x0045DB50 (__thiscall, 4 stack dwords) logs this + args, returns a random EAX and REWRITES the byte at (this->0x1256)+0x478 (kept / zeroed / changed) and sometimes repoints
//    this->0x1256 at a second block, so the "before" byte, the pointer re-read and the byte re-read are all exercised;
//  * slot 291 (vtable mock, 5 stack dwords) logs this + args;
//  * 0x005C1E00 (__fastcall ECX=a2, EDX=a4, no stack args, float result in ST0) is a __fastcall mock returning a scripted float (zeros, +-1, denormal, huge, NaN, inf, random):
//    the value the original stores with FSTP m32 and passes on is logged by 0x0051F6E0's mock as raw bits, so every bit is compared;
//  * 0x0051F6E0 (__thiscall, 2 stack dwords: the float bits and a3) returns a random EAX which must come back unchanged.
// Run at FNLAB_PC=24/53/64: the mock hands back ST0 as an exact float, so the FSTP rounding step is the only place precision could show.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf377.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_o2[2] = {nullptr, nullptr};

uint32_t __fastcall M45DB50(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(0x0045DB50, self, a1, a2, a3, a4);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    uint8_t* cur = g_o2[lab::get32(g_self, 0x1256) == (uint32_t)(uintptr_t)g_o2[1] ? 1 : 0];
    switch (k & 3) {                                                                 // what the callee does to the byte at +0x478
        case 0: break;                                                               // unchanged
        case 1: cur[0x478] = 0; break;                                               // cleared
        case 2: cur[0x478] = (uint8_t)(cur[0x478] + 1 + ((k >> 8) & 0x7F)); break;   // changed (never equal to the old value)
        default: cur[0x478] = (uint8_t)(k >> 16); break;                              // anything
    }
    if (k & 4) lab::putp(g_self, 0x1256, g_o2[(k >> 3) & 1]);                       // the pointer itself moves: the second read must go through it again
    return r;
}
float __fastcall M5C1E00(uint32_t a, uint32_t b) {
    lab::rec(0x005C1E00, nullptr, a, b);
    const uint32_t bits = lab::specialF32(lab::g_env.ret);
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
} // namespace

LAB_TEST(0x0051FAD0, 136, ZHITMAN2_vf377) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051FAD0;
    lab::MockVT vt;
    vt.set(291, (void*)&lab::MockU32<291, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0045DB50, (void*)&M45DB50);
    cm.mock(0x005C1E00, (void*)&M5C1E00);
    cm.mock(0x0051F6E0, (void*)&lab::MockU32<0x0051F6E0, uint32_t, uint32_t>::fn);
    cm.sites({0x0051FAF8, 0x0051FB41, 0x0051FB4C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300], o2a[0x500], o2b[0x500];
    g_self = self; g_o2[0] = o2a; g_o2[1] = o2b;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o2a, sizeof o2a);
    sc.add(o2b, sizeof o2b);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o2a, sizeof o2a);
        lab::fill(c.rng, o2b, sizeof o2b);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x1256, c.rng.coin() ? o2a : o2b);
        if (c.rng.below(4) == 0) { o2a[0x478] = 0; o2b[0x478] = 0; }                // `test bl,bl` takes the zero side
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZHITMAN2_vf377(self, nullptr, a1, a2, a3, a4); });
    }
}

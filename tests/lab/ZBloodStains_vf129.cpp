// Differential test: ZBloodStains_vf129 (0x0044C1B0) against the original code. g_pSysInterface (0x006A8C64) is the standard sysif fixture; blk+0x18A0 points at one of two B blocks whose
// dword +0x18 points at one of three X objects (each with its own MockVT: slot 51 = count function, slot 18 = the colour-array consumer). The REAL __ftol (0x005A145C) runs on both sides.
//   slot 51 (esi): logs esi, returns the count n (0, 1, 2, 32 and 0..32 random: the original's frame holds 32 * 3 dwords), and often rewrites memory the function re-reads afterwards:
//        blk+0x18A0, B->+0x18 (so the second call's receiver is another X: it must be re-read), T1[idx] (esi must NOT be re-read), this+0x40 and T2[idx].
//   slot 18 (esi, 2, buf, 3n): logs esi, the constant, the count and a hash + the first 3n dwords of buf (compared by value: a stack buffer), then overwrites the WHOLE 0x180-byte buffer
//        (R2: the room the original reserves) and again rewrites this+0x40 / T2[idx] / the object dwords, so the final reads are checked in position.
// t covers: exact fractions (alpha 0..255), t < 0 (alpha > 0xFF clamps), t > 1 (negative -> unsigned clamp), +-0, 1.0, NaN (quiet and signalling), inf, denormals, random bits. The x87 status
// word (TOP / exception flags) is compared after each case, at FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBloodStains_vf129.cpp"

namespace {
alignas(16) uint8_t g_self[0x80];
alignas(16) uint8_t g_T1[0x40], g_T2[0x40], g_T2b[0x40];
alignas(16) uint8_t g_O[8][0x50], g_Ob[8][0x50];
alignas(16) uint8_t g_B[2][0x40];
alignas(16) uint8_t g_X[3][0x40];
uint8_t* g_sysblk = nullptr;
uint32_t g_idx = 0;

__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }

void Perturb(uint32_t k) {
    if (k & 0x01) lab::putp(g_sysblk, 0x18A0, g_B[(k >> 1) & 1]);
    if (k & 0x04) lab::putp(g_B[(k >> 3) & 1], 0x18, g_X[(k >> 4) % 3]);
    if (k & 0x40) lab::putp(g_self, 0x40, (k & 0x80) ? g_T2b : g_T2);
    if (k & 0x100) lab::putp((k & 0x200) ? g_T2b : g_T2, g_idx * 4, (k & 0x400) ? g_Ob[g_idx] : g_O[g_idx]);
    if (k & 0x800) lab::put32(g_T1, g_idx * 4, lab::ret32());
}
uint32_t __fastcall Slot51(void* self, void*, uint32_t esi) {
    lab::rec(51, self, esi);
    const uint32_t r = lab::ret32();
    uint32_t n;
    switch (r & 7) { case 0: n = 0; break; case 1: n = 1; break; case 2: n = 32; break; case 3: n = 2; break; default: n = (r >> 8) % 33; break; }
    Perturb(lab::ret32());
    return n;
}
uint32_t __fastcall Slot18(void* self, void*, uint32_t esi, uint32_t two, uint32_t* buf, uint32_t n) {
    lab::rec(18, self, esi, two, n);
    uint32_t h = 0;
    for (uint32_t i = 0; i < n && i < 96; ++i) { h = h * 31 + buf[i]; lab::g_env.log.push_back(buf[i]); }
    lab::g_env.log.push_back(h);
    memset(buf, 0x5A, 0x180);                                  // the whole room of the original's frame
    buf[0] = lab::ret32(); buf[95] = lab::ret32();
    Perturb(lab::ret32());
    return lab::ret32();
}
float AlphaT(lab::Rng& r) {                                    // t such that (1 - t) * 255 hits a chosen alpha
    const uint32_t m = r.below(10);
    if (m < 3) return 1.0f - (float)r.below(257) / 255.0f;
    if (m == 3) return -(float)r.below(1000) / 100.0f;
    if (m == 4) return 1.0f + (float)r.below(1000) / 100.0f;
    if (m == 5) return r.f(-0.1f, 1.1f);
    if (m == 6) { static const float k[] = {0.0f, 1.0f, -0.0f, 0.5f, 1.0f / 255.0f, 254.0f / 255.0f}; return k[r.below(6)]; }
    return 0.0f;
}
} // namespace

LAB_TEST(0x0044C1B0, 172, ZBloodStains_vf129) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044C1B0;
    lab::SysIf sys;
    g_sysblk = sys.blk;
    lab::MockVT vtX[3];
    for (auto& v : vtX) { v.set(51, (void*)&Slot51); v.set(18, (void*)&Slot18); }
    lab::CallMocks cm;                                         // __ftol (0x005A145C, site 0x0044C1CF) stays real on both sides
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_T1, sizeof g_T1); sc.add(g_T2, sizeof g_T2); sc.add(g_T2b, sizeof g_T2b);
    for (auto& o : g_O) sc.add(o, sizeof o);
    for (auto& o : g_Ob) sc.add(o, sizeof o);
    for (auto& b : g_B) sc.add(b, sizeof b);
    for (auto& x : g_X) sc.add(x, sizeof x);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_T1, sizeof g_T1);
        lab::fill(c.rng, g_T2, sizeof g_T2);
        lab::fill(c.rng, g_T2b, sizeof g_T2b);
        for (auto& o : g_O) lab::fill(c.rng, o, sizeof o);
        for (auto& o : g_Ob) lab::fill(c.rng, o, sizeof o);
        for (auto& b : g_B) lab::fill(c.rng, b, sizeof b);
        for (auto& x : g_X) lab::fill(c.rng, x, sizeof x);
        sys.fill(c.rng);
        for (int k = 0; k < 3; ++k) lab::putp(g_X[k], 0, vtX[k].slot);
        for (int k = 0; k < 2; ++k) lab::putp(g_B[k], 0x18, g_X[c.rng.below(3)]);
        lab::putp(sys.blk, 0x18A0, g_B[c.rng.below(2)]);
        lab::putp(g_self, 0x4C, g_T1);
        lab::putp(g_self, 0x40, g_T2);
        for (int k = 0; k < 8; ++k) { lab::putp(g_T2, k * 4, g_O[k]); lab::putp(g_T2b, k * 4, g_Ob[k]); lab::put32(g_T1, k * 4, c.rng.u32()); }
        for (auto& o : g_O) if (c.rng.below(4) == 0) lab::put32(o, 0x3C, 0xFEFFFFFFu | (c.rng.u32() & 0x01000000u));
        const uint32_t idx = c.rng.below(8);
        g_idx = idx;
        uint32_t tb;
        if (c.rng.below(5) == 0) tb = lab::specialF32(c.rng);
        else { const float t = AlphaT(c.rng); memcpy(&tb, &t, 4); }
        uint32_t swO = 0, swM = 0;
        Fnclex();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); void* const r = original(g_self, idx, tb); swO = FpuSw(); return (uint32_t)(uintptr_t)r; },
                  [&] { Fnclex(); void* const r = h2::impl::ZBloodStains_vf129(g_self, nullptr, idx, tb); swM = FpuSw(); return (uint32_t)(uintptr_t)r; });
        c.eq32(swO, swM, "x87 status word after");
    }
}

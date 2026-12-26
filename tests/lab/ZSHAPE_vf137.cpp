// Differential test: ZSHAPE_vf137 (0x00451620) against the original code. Lab v2: the two direct callees are mocked (tests/lab/callmock.h):
//   0x0044F750  __thiscall(this), plain RET -> pointer to the point count (a dword in its own block, so the post-state shows it is only read)
//   0x0044F730  __thiscall(this), plain RET -> the point array address (an arbitrary pointer value: the original only compares it with the argument)
// The result is left in ST0 by the original: it is read as a `double` on both sides and the FULL 64 bits are compared (not the 1e-5 float tolerance), including the
// +infinity produced by 1/0 (count 1) and the 0.0 of the not-found / empty cases. Run it at 24, 53 and 64-bit precision control (FNLAB_PC) for the x87 rounding.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHAPE_vf137.cpp"

namespace {
alignas(16) uint8_t g_cnt[16];
uint32_t g_pts = 0;
uint32_t __fastcall MockCount(void* self, void*) {
    lab::rec(0x0044F750, self);
    return (uint32_t)(uintptr_t)g_cnt;
}
uint32_t __fastcall MockPoints(void* self, void*) {
    lab::rec(0x0044F730, self);
    return g_pts;
}
uint64_t bitsOf(double d) { uint64_t u; memcpy(&u, &d, 8); return u; }
} // namespace

LAB_TEST(0x00451620, 78, ZSHAPE_vf137) {
    typedef double(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00451620;
    lab::CallMocks cm;
    cm.mock(0x0044F750, (void*)&MockCount);
    cm.mock(0x0044F730, (void*)&MockPoints);
    cm.sites({0x00451624, 0x0045162D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_cnt, sizeof g_cnt);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_cnt, sizeof g_cnt);
        uint32_t n = c.rng.below(14);
        if (c.rng.below(8) == 0) n = 1;
        lab::put32(g_cnt, 0, n);
        g_pts = (c.rng.below(4) == 0) ? c.rng.u32() : 0x10000000u + 4u * c.rng.below(0x1000);
        uint32_t p;
        switch (c.rng.below(6)) {
            case 0: p = c.rng.u32(); break;                                              // unrelated pointer
            case 1: p = g_pts + 0x24u * n; break;                                        // one past the last point
            case 2: p = g_pts + 0x24u * c.rng.below(n ? n : 1) + 4u * (1 + c.rng.below(8)); break;   // inside a point, not at its start
            case 3: p = g_pts - 0x24u; break;
            default: p = g_pts + 0x24u * c.rng.below(n + 1); break;                      // a point (or one past the end)
        }
        uint64_t bo = 0, bm = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const double r = original(self, (const void*)(uintptr_t)p); bo = bitsOf(r); return (uint32_t)bo; },
                  [&] { const double r = h2::impl::ZSHAPE_vf137(self, nullptr, (const void*)(uintptr_t)p); bm = bitsOf(r); return (uint32_t)bm; });
        c.eq32((uint32_t)(bo >> 32), (uint32_t)(bm >> 32), "ST0 high dword");
    }
}

// Differential test: ZBloodSplatters_vf130 (0x0044DBA0) against the original code. No calls. Copies c*24 bytes (rep movsd of c*6 dwords; the rep movsb tail count is
// ((c*3)<<3)&3, always 0: the instruction runs with ECX = 0 only) from src to this+0x388+a*0x300. EAX = a*0x300 (what lea/shl left). Cases: c = 0 and small counts, src in a separate
// buffer (aligned and unaligned), src overlapping the destination at many distances in both directions (a forward rep movsd smears the source when dst > src), src == dst.
#include "lab.h"
#include "../../src/engine/ZBloodSplatters_vf130.cpp"

LAB_TEST(0x0044DBA0, 54, ZBloodSplatters_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const void*, uint32_t);          // RET 12
    const Fn original = (Fn)0x0044DBA0;
    alignas(16) static uint8_t obj[0x1000];
    alignas(16) static uint8_t ext[0x400];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(ext, sizeof ext);
    static const int deltas[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 23, 24, 25, 47, 48, 49, 96, 100, 0x100, 0x200};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, ext, sizeof ext);
        const uint32_t a = c.rng.u32() % 3;
        const uint32_t cnt = (i & 15) == 0 ? 0u : (c.rng.u32() % 4 == 0 ? c.rng.u32() % 11 : c.rng.u32() % 4);
        uint8_t* const self = obj + (c.rng.u32() & 3);                                  // this need not be aligned either
        uint8_t* const dst = self + 0x388 + a * 0x300;
        const uint8_t* src;
        if (c.rng.u32() % 3 == 0) src = ext + (c.rng.u32() & 7);                        // separate buffer
        else {
            int d = deltas[c.rng.u32() % (sizeof deltas / sizeof deltas[0])];
            if (c.rng.coin()) d = -d;
            src = dst + d;                                                              // overlapping / aliasing
        }
        lab::Both(c, sc, 1u, [&] { return original(self, a, src, cnt); }, [&] { return h2::impl::ZBloodSplatters_vf130(self, nullptr, a, src, cnt); });
    }
}

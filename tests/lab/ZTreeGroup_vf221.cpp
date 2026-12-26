// Differential test: ZTreeGroup_vf221 (0x005C8DB0) against the original code. x87: the original really runs _ftol (0x005A145C) six times; ours does the same
// conversion in C++, so every stored cell value (int truncation incl. negative values, |v| >= 2^31 wrapping to the low dword, NaN / inf / >= 2^63 -> 0) is
// compared bit for bit with the real routine. The final call 0x005C85C0 (__thiscall, 5 stack dwords, RET 20) is mocked: it logs `this` and all arguments and
// returns a full random EAX which must come back unchanged. Some cases make `out` overlap `this` (out = this + 8) so the re-reads of this+0x14 / out+0xC after
// the stores are checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf221.cpp"

namespace {
float vf221_pow10(int k) { float f = 1.0f; for (int i = 0; i < k; ++i) f *= 10.0f; return f; }
float vf221_grid(lab::Rng& r, int lim) { return 0.25f * (float)((int)r.below((uint32_t)(8 * lim + 1)) - 4 * lim); }
float vf221_special(lab::Rng& r) { float f; const uint32_t v = lab::specialF32(r); memcpy(&f, &v, 4); return f; }   // incl. NaN (signalling too), inf, denormal
} // namespace

LAB_TEST(0x005C8DB0, 249, ZTreeGroup_vf221) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, const void*, const void*);
    const Fn original = (Fn)0x005C8DB0;
    lab::CallMocks cm;
    cm.mock(0x005C85C0, (void*)&lab::MockU32<0x005C85C0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005C8E9A});                                              // the `call 0x005c85c0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t selfBlk[0x80], tree[0x60], outBlk[0x50], p0[0x10], p1[0x10];
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(tree, sizeof tree);
    sc.add(outBlk, sizeof outBlk);
    sc.add(p0, sizeof p0);
    sc.add(p1, sizeof p1);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, tree, sizeof tree);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        lab::putp(selfBlk, 0x14, tree);
        float org[3], sc1, a[3], b[3];
        const uint32_t t = c.rng.below(10);
        for (int k = 0; k < 3; ++k) {
            switch (t) {
                case 5:  org[k] = c.rng.f(-10.0f, 10.0f); a[k] = c.rng.f(-30000.0f, -4000.0f); b[k] = c.rng.f(-30000.0f, -4000.0f); break;   // negative cell values
                case 6:  org[k] = vf221_grid(c.rng, 8); a[k] = vf221_grid(c.rng, 64); b[k] = vf221_grid(c.rng, 64); break;                   // exact binary fractions
                case 8:  org[k] = c.rng.f(-1000.0f, 1000.0f); a[k] = c.rng.f(-1.0e6f, 1.0e6f); b[k] = c.rng.f(-1.0e6f, 1.0e6f); break;        // beyond 32 bits
                default: org[k] = c.rng.f(-100.0f, 100.0f); a[k] = c.rng.f(-1000.0f, 1000.0f); b[k] = c.rng.f(-1000.0f, 1000.0f); break;
            }
        }
        switch (t) {
            case 5:  sc1 = c.rng.f(1.0f, 10.0f); break;
            case 6:  { static const float k[] = {0.25f, 0.5f, 1.0f, 2.0f, 4.0f}; sc1 = k[c.rng.below(5)]; } break;
            case 7:  { static const float k[] = {0.5f, 1.0f, 2.0f, 4.0f}; sc1 = k[c.rng.below(4)];                         // points just around cell value 0 (negative side too)
                       for (int q = 0; q < 3; ++q) { org[q] = vf221_grid(c.rng, 4); a[q] = org[q] - 32768.0f / sc1 + 0.25f * (float)((int)c.rng.below(9) - 4);
                                                     b[q] = org[q] - 32768.0f / sc1 + 0.25f * (float)((int)c.rng.below(9) - 4); } } break;
            case 8:  sc1 = vf221_pow10((int)c.rng.below(31)) * c.rng.f(0.5f, 5.0f); break;                                   // up to ~1e31: past 2^63 as well
            default: sc1 = c.rng.f(0.01f, 8.0f); break;
        }
        if (t == 9 || c.rng.below(10) == 0) {                            // specials in random places
            for (int k = 0; k < 3; ++k) { if (c.rng.below(3) == 0) org[k] = vf221_special(c.rng); if (c.rng.below(3) == 0) a[k] = vf221_special(c.rng); if (c.rng.below(3) == 0) b[k] = vf221_special(c.rng); }
            if (c.rng.below(3) == 0) sc1 = vf221_special(c.rng);
        }
        for (int k = 0; k < 3; ++k) { lab::putF(selfBlk, 4 + 4 * k, org[k]); lab::putF(p0, 4 * k, a[k]); lab::putF(p1, 4 * k, b[k]); }
        lab::putF(selfBlk, 0x10, sc1);
        void* out = (c.rng.below(5) == 0) ? (void*)(selfBlk + 8) : (void*)outBlk;                                             // sometimes overlapping `this`
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(selfBlk, out, p0, p1); }, [&] { return h2::impl::ZTreeGroup_vf221(selfBlk, nullptr, out, p0, p1); });
    }
}

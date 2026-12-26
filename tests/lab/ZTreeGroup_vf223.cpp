// Differential test: ZTreeGroup_vf223 (0x005C90A0) against the original code. x87: the original really runs _ftol (0x005A145C) three times; ours does the same
// conversion in C++, so every stored cell value (int truncation incl. negative values, |v| >= 2^31 wrapping to the low dword, NaN / inf / >= 2^63 -> 0) is
// compared bit for bit with the real routine. The final call 0x005C8C20 (__thiscall, 4 stack dwords, RET 16) is mocked: it logs `this` and all arguments and
// returns a full random EAX which must come back unchanged. Some cases make `out` overlap `this` so that out+0xC (out = this + 8), out+0x10 (out = this + 4) or
// out+0x2C (out = this - 0x18) is the field this+0x14, and others make `p` overlap `out` (p = out + 0x34, so the 2nd and 3rd component are read after the first
// cell value has been stored): the original reads this+0x14 three times, each after more stores, and reads the components in between the stores.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf223.cpp"

namespace {
float vf223_pow10(int k) { float f = 1.0f; for (int i = 0; i < k; ++i) f *= 10.0f; return f; }
float vf223_grid(lab::Rng& r, int lim) { return 0.25f * (float)((int)r.below((uint32_t)(8 * lim + 1)) - 4 * lim); }
float vf223_special(lab::Rng& r) { float f; const uint32_t v = lab::specialF32(r); memcpy(&f, &v, 4); return f; }   // incl. NaN (signalling too), inf, denormal
} // namespace

LAB_TEST(0x005C90A0, 140, ZTreeGroup_vf223) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, const void*);
    const Fn original = (Fn)0x005C90A0;
    lab::CallMocks cm;
    cm.mock(0x005C8C20, (void*)&lab::MockU32<0x005C8C20, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005C9121});                                              // the `call 0x005c8c20` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t selfBlk[0x100], tree[0x60], outBlk[0x60], pBlk[0x10];
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(tree, sizeof tree);
    sc.add(outBlk, sizeof outBlk);
    sc.add(pBlk, sizeof pBlk);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, tree, sizeof tree);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        uint8_t* const self = selfBlk + 0x20;                           // `this` (room before it for out = this - 0x18)
        lab::putp(self, 0x14, tree);
        float org[3], sc1, a[3];
        const uint32_t t = c.rng.below(10);
        for (int k = 0; k < 3; ++k) {
            switch (t) {
                case 5:  org[k] = c.rng.f(-10.0f, 10.0f); a[k] = c.rng.f(-30000.0f, -4000.0f); break;                      // negative cell values
                case 6:  org[k] = vf223_grid(c.rng, 8); a[k] = vf223_grid(c.rng, 64); break;                               // exact binary fractions
                case 8:  org[k] = c.rng.f(-1000.0f, 1000.0f); a[k] = c.rng.f(-1.0e6f, 1.0e6f); break;                      // beyond 32 bits
                default: org[k] = c.rng.f(-100.0f, 100.0f); a[k] = c.rng.f(-1000.0f, 1000.0f); break;
            }
        }
        switch (t) {
            case 5:  sc1 = c.rng.f(1.0f, 10.0f); break;
            case 6:  { static const float k[] = {0.25f, 0.5f, 1.0f, 2.0f, 4.0f}; sc1 = k[c.rng.below(5)]; } break;
            case 7:  { static const float k[] = {0.5f, 1.0f, 2.0f, 4.0f}; sc1 = k[c.rng.below(4)];                         // points just around cell value 0 (negative side too)
                       for (int q = 0; q < 3; ++q) { org[q] = vf223_grid(c.rng, 4); a[q] = org[q] - 32768.0f / sc1 + 0.25f * (float)((int)c.rng.below(9) - 4); } } break;
            case 8:  sc1 = vf223_pow10((int)c.rng.below(31)) * c.rng.f(0.5f, 5.0f); break;                                   // up to ~1e31: past 2^63 as well
            default: sc1 = c.rng.f(0.01f, 8.0f); break;
        }
        if (t == 9 || c.rng.below(10) == 0) {                            // specials in random places
            for (int k = 0; k < 3; ++k) { if (c.rng.below(3) == 0) org[k] = vf223_special(c.rng); if (c.rng.below(3) == 0) a[k] = vf223_special(c.rng); }
            if (c.rng.below(3) == 0) sc1 = vf223_special(c.rng);
        }
        for (int k = 0; k < 3; ++k) { lab::putF(self, 4 + 4 * k, org[k]); lab::putF(pBlk, 4 * k, a[k]); }
        lab::putF(self, 0x10, sc1);
        void* out = outBlk;
        const void* p = pBlk;
        const uint32_t mode = c.rng.below(10);
        if (mode == 0) out = self + 8;                                   // out+0xC == this+0x14
        if (mode == 2) out = self + 4;                                   // out+0x10 == this+0x14
        if (mode == 3) out = self - 0x18;                                // out+0x2C == this+0x14
        if (mode == 1) {                                                 // p overlaps out: p = out + 0x34, the components are read after out+0x38/0x3C were stored
            for (int k = 0; k < 3; ++k) lab::putF(outBlk, 0x34 + 4 * k, a[k]);
            p = outBlk + 0x34;
        }
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, out, p); }, [&] { return h2::impl::ZTreeGroup_vf223(self, nullptr, out, p); });
    }
}

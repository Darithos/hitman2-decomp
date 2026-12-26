// Differential test: ZROOM_vf215 (0x0044E990) against the original code, with scripted entry / child lists and random flag dwords; the output array is compared too.
#include "lab.h"
#include "../../src/engine/ZROOM_vf215.cpp"

namespace {
uint8_t (*g_R)[0x60] = nullptr;
uint8_t (*g_K)[0x60] = nullptr;
uint32_t g_rpos = 0, g_rcount = 0, g_kpos = 0, g_kcount = 0;
void __fastcall Slot18(void* self, void*, uint32_t* cookie) { lab::rec(18, self); *cookie = lab::ret32(); }
// slot 20: the next entry with a non-zero cookie, then a zero cookie (and a junk result that must be ignored)
void* __fastcall Slot20(void* self, void*, uint32_t* cookie) {
    lab::rec(20, self);
    if (g_rpos < g_rcount) { *cookie = 1u | lab::ret32(); return g_R[g_rpos++]; }
    *cookie = 0;
    return g_R[0];
}
// slot 163 of an entry's sub-object (bit 0x10000 random); a fresh enumeration of the children starts at the second one (the first is at +0x8)
uint32_t __fastcall Slot163(void* self, void*) { lab::rec(163, self); g_kpos = 1; return lab::ret32(); }
// slot 21: the "cur" local of the caller is advanced to the next child (or 0); it lives on the stack, so it is not logged
void __fastcall Slot21(void* self, void*, uint32_t* cur) { lab::rec(21, self); *cur = (g_kpos < g_kcount) ? (uint32_t)(uintptr_t)g_K[g_kpos++] : 0u; }
} // namespace

LAB_TEST(0x0044E990, 265, ZROOM_vf215) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044E990;
    lab::MockVT vtList, vtSub;
    vtList.set(18, (void*)&Slot18);
    vtList.set(20, (void*)&Slot20);
    vtSub.set(163, (void*)&Slot163);
    vtSub.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0xB0], list[0x40];
    alignas(16) uint8_t R[4][0x60], S[4][0x20], T[4][0x30], K[4][0x60], SK[4][0x20], TK[4][0x30];
    alignas(16) uint32_t outBuf[16];
    g_R = R;
    g_K = K;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(R, sizeof R);
    sc.add(S, sizeof S);
    sc.add(T, sizeof T);
    sc.add(K, sizeof K);
    sc.add(SK, sizeof SK);
    sc.add(TK, sizeof TK);
    sc.add(outBuf, sizeof outBuf);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, R, sizeof R);
        lab::fill(c.rng, S, sizeof S);
        lab::fill(c.rng, T, sizeof T);                             // the flag dwords at T+0x23 / TK+0x23: random bits, so each of 0x800000 / 0x100000 is set half the time
        lab::fill(c.rng, K, sizeof K);
        lab::fill(c.rng, SK, sizeof SK);
        lab::fill(c.rng, TK, sizeof TK);
        lab::fill(c.rng, outBuf, sizeof outBuf);
        lab::putp(list, 0, vtList.slot);
        lab::putp(self, 0x9B, (c.rng.below(8) == 0) ? nullptr : list);          // unaligned field
        for (int k = 0; k < 4; ++k) {
            lab::putp(R[k], 0x54, (c.rng.below(6) == 0) ? nullptr : (void*)S[k]);
            lab::putp(S[k], 0, vtSub.slot);
            lab::putp(S[k], 0x8, (c.rng.below(4) == 0) ? nullptr : (void*)K[0]);
            lab::putp(S[k], 0xC, T[k]);
            lab::putp(K[k], 0x54, (c.rng.below(6) == 0) ? nullptr : (void*)SK[k]);
            lab::putp(SK[k], 0xC, TK[k]);
        }
        g_rcount = c.rng.below(5);                                 // 0..4 entries, 0..4 children
        g_kcount = c.rng.below(5);
        const uint32_t o = c.rng.below(9), e = c.rng.below(13);   // end <= out happens too
        const uint32_t out = (uint32_t)(uintptr_t)(outBuf + o), end = (uint32_t)(uintptr_t)(outBuf + e);
        auto run = [&](auto&& f) { g_rpos = 0; g_kpos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self, out, end); }); }, [&] { return run([&] { return h2::impl::ZROOM_vf215(self, nullptr, out, end); }); });
    }
}

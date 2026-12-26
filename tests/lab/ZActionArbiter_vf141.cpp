// Differential test: ZActionArbiter_vf141 (0x00462060) against the original code, with scripted entry lists (small keys) and a source that may be an entry itself.
#include "lab.h"
#include "../../src/engine/ZActionArbiter_vf141.cpp"

namespace {
uint8_t (*g_N)[0x20] = nullptr;
uint32_t g_n = 0, g_pos = 0;
void __fastcall Slot18(void* self, void*, uint32_t*) { lab::rec(18, self); g_pos = 0; }
void* __fastcall Slot21(void* self, void*, uint32_t*) { lab::rec(21, self); return (g_pos < g_n) ? (void*)g_N[g_pos++] : nullptr; }
} // namespace

LAB_TEST(0x00462060, 221, ZActionArbiter_vf141) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00462060;
    lab::MockVT vt;
    vt.set(18, (void*)&Slot18);
    vt.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0x60], src[0x20], N[5][0x20];
    g_N = N;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(N, sizeof N);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, N, sizeof N);
        lab::putp(self, 0x40, vt.slot);
        lab::put32(src, 0, c.rng.below(3));                         // key: small, so several entries match
        lab::put32(src, 4, c.rng.below(3));                         // compared with N[2] by the original's (dead) float block
        for (auto& n : N) { lab::put32(n, 0, c.rng.below(3)); lab::put32(n, 8, c.rng.below(3)); }
        const uint8_t* s = src;
        if (c.rng.below(8) == 0) s = N[c.rng.below(5)];              // the source may be one of the entries (the copy is interleaved)
        g_n = c.rng.below(6);
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self, s); }); }, [&] { return run([&] { return h2::impl::ZActionArbiter_vf141(self, nullptr, s); }); });
    }
}

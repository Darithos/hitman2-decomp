// Differential test: ZWINOBJSPRITEHOLDER_vf011 (0x005AE130) against the original code, with scripted element lists (first dwords small, so there are repeats).
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf011.cpp"

namespace {
uint8_t (*g_el)[0x10] = nullptr;
uint32_t g_n = 0, g_pos = 0;
void __fastcall Slot18(void* self, void*, uint32_t*) { lab::rec(18, self); g_pos = 0; }
void* __fastcall Slot21(void* self, void*, uint32_t*) { lab::rec(21, self); return (g_pos < g_n) ? (void*)g_el[g_pos++] : nullptr; }
} // namespace

LAB_TEST(0x005AE130, 78, ZWINOBJSPRITEHOLDER_vf011) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AE130;
    lab::MockVT vt;
    vt.set(18, (void*)&Slot18);
    vt.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0x40], el[6][0x10];
    g_el = el;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(el, sizeof el);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, el, sizeof el);
        lab::putp(self, 0, vt.slot);
        g_n = c.rng.below(7);
        for (auto& e : el) lab::put32(e, 0, c.rng.below(8));       // small first dwords: repeats and misses are both common
        const uint32_t v = c.rng.below(9);
        void* s = (c.rng.below(10) == 0) ? nullptr : (void*)self;
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)run([&] { return original(s, v); }); }, [&] { return (uint32_t)(uintptr_t)run([&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf011(s, nullptr, v); }); });
    }
}

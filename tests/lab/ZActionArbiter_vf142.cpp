// Differential test: ZActionArbiter_vf142 (0x00462000) against the original code, with scripted entry lists of 0..5.
#include "lab.h"
#include "../../src/engine/ZActionArbiter_vf142.cpp"

namespace {
uint8_t (*g_E)[0x10] = nullptr;
uint32_t g_n = 0, g_pos = 0;
void __fastcall Slot18(void* self, void*, uint32_t*) { lab::rec(18, self); g_pos = 0; }
void* __fastcall Slot21(void* self, void*, uint32_t*) { lab::rec(21, self); return (g_pos < g_n) ? (void*)g_E[g_pos++] : nullptr; }
} // namespace

LAB_TEST(0x00462000, 84, ZActionArbiter_vf142) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = the last vf21 result (always 0)
    const Fn original = (Fn)0x00462000;
    lab::MockVT vt;
    vt.set(18, (void*)&Slot18);
    vt.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0x60], E[5][0x10];
    g_E = E;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(E, sizeof E);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, E, sizeof E);
        lab::putp(self, 0x40, vt.slot);                             // the embedded collection starts at this+0x40
        g_n = c.rng.below(6);
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self); }); }, [&] { return run([&] { return h2::impl::ZActionArbiter_vf142(self, nullptr); }); });
    }
}

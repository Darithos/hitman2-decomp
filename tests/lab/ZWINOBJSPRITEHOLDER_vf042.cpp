// Differential test: ZWINOBJSPRITEHOLDER_vf042 (0x005AEEA0) against the original code, with scripted enumerations of 0..6 elements and n = 0..7.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf042.cpp"

namespace {
uint32_t g_el[8];
uint32_t g_n = 0, g_pos = 0;
void __fastcall Slot18(void* self, void*, uint32_t*) { lab::rec(18, self); g_pos = 0; }
uint32_t __fastcall Slot21(void* self, void*, uint32_t*) { lab::rec(21, self); return (g_pos < g_n) ? g_el[g_pos++] : 0u; }
uint32_t __fastcall Slot20(void* self, void*, uint32_t* ck) {
    lab::rec(20, self);
    if (g_pos < g_n) { *ck = 1u | lab::ret32(); return g_el[g_pos++]; }
    *ck = 0;
    return lab::ret32();                                           // junk that must be ignored
}
void __fastcall Slot17(void* self, void*, uint32_t*) { lab::rec(17, self); }
} // namespace

LAB_TEST(0x005AEEA0, 85, ZWINOBJSPRITEHOLDER_vf042) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AEEA0;
    lab::MockVT vt;
    vt.set(18, (void*)&Slot18);
    vt.set(20, (void*)&Slot20);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        g_n = c.rng.below(7);
        for (auto& e : g_el) e = 0x2000u + 4u * c.rng.below(0x40);
        const uint32_t n = c.rng.below(8);
        void* s = (c.rng.below(10) == 0) ? nullptr : (void*)self;
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(s, n); }); }, [&] { return run([&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf042(s, nullptr, n); }); });
    }
}

// Differential test: ZWINOBJSPRITEHOLDER_vf008 (0x005AE010) against the original code, with mock enumeration slots 18 / 21 and a null `this` now and then.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf008.cpp"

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
uint32_t __fastcall Slot17(void* self, void*, uint32_t*) { lab::rec(17, self); return lab::ret32(); }   // its EAX is the function's result on a match
} // namespace

LAB_TEST(0x005AE010, 87, ZWINOBJSPRITEHOLDER_vf008) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);   // EAX = vf17 result on a match, 0 when the enumeration runs dry, the caller's EAX for a null `this`
    lab::EaxThunk th(0x005AE010);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(18, (void*)&Slot18);
    vt.set(17, (void*)&Slot17);
    vt.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        g_n = c.rng.below(6);
        for (auto& e : g_el) e = 0x1000u + 4u * c.rng.below(0x40);   // distinct-ish non-zero element values (some repeats)
        const uint32_t v = (c.rng.below(3) == 0) ? 0x1000u + 4u * c.rng.below(0x40) : g_el[c.rng.below(6)];
        void* s = (c.rng.below(10) == 0) ? nullptr : (void*)self;      // a null `this` is checked first
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        const uint32_t k = c.rng.u32();                                // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(s, v); }); }, [&] { return run([&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf008(s, k, v); }); });
    }
}

// Differential test: ZEngineDataBase_PopScene (0x0041CD00) against the original code, with a mock vtable for the list embedded at this+0x18.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_PopScene.cpp"

namespace {
uint8_t (*g_el)[0x10] = nullptr;
uint32_t g_pos = 0, g_count = 0;
void __fastcall Slot18(void* self, void*, uint32_t* cookie) { lab::rec(18, self); *cookie = lab::ret32(); g_pos = 0; }
void* __fastcall Slot21(void* self, void*, uint32_t* cookie) {
    lab::rec(21, self);
    *cookie = lab::ret32();
    return (g_pos < g_count) ? (void*)g_el[g_pos++] : nullptr;
}
uint32_t __fastcall Slot17(void* self, void*, uint32_t*) { lab::rec(17, self); return lab::ret32(); }   // the cookie lives on the caller's stack, so it is not logged; its result reaches EAX
} // namespace

LAB_TEST(0x0041CD00, 126, ZEngineDataBase_PopScene) {
    typedef uint32_t(__thiscall * Fn)(void*);                          // EAX = last vf21 result, or vf17's result
    const Fn original = (Fn)0x0041CD00;
    lab::MockVT vt;
    vt.set(17, (void*)&Slot17);
    vt.set(18, (void*)&Slot18);
    vt.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t el[5][0x10];
    g_el = el;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(el, sizeof el);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, el, sizeof el);
        lab::putp(self, 0x18, vt.slot);
        for (auto& e : el)                                         // the flag bytes at +4 / +5 / +6: set or clear, independently
            for (int b = 4; b <= 6; ++b) e[b] = (c.rng.below(3) == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        g_count = c.rng.below(6);                                  // 0..5 entries in the list
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self); }); }, [&] { return run([&] { return h2::impl::ZEngineDataBase_PopScene(self, nullptr); }); });
    }
}

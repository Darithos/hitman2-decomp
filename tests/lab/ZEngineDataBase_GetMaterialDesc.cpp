// Differential test: ZEngineDataBase_GetMaterialDesc (0x00422C70) against the original code, with a mock vtable for the list embedded at this+0xAEC.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_GetMaterialDesc.cpp"

namespace {
uint8_t (*g_el)[0x40] = nullptr;
uint32_t g_pos = 0, g_count = 0;
void __fastcall Slot18(void* self, void*, uint32_t* cookie) { lab::rec(18, self); *cookie = lab::ret32(); }
// slot 20: while entries remain the cookie is non-zero and the entry is returned; at the end the cookie is 0 and the returned value is junk (it must be ignored)
void* __fastcall Slot20(void* self, void*, uint32_t* cookie) {
    lab::rec(20, self);
    if (g_pos < g_count) { *cookie = 1u | lab::ret32(); return g_el[g_pos++]; }
    *cookie = 0;
    return (lab::ret32() & 1) ? (void*)g_el[0] : nullptr;
}
} // namespace

LAB_TEST(0x00422C70, 86, ZEngineDataBase_GetMaterialDesc) {
    typedef void*(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x00422C70;
    lab::MockVT vt;
    vt.set(18, (void*)&Slot18);
    vt.set(20, (void*)&Slot20);
    alignas(16) uint8_t self[0xB00];
    alignas(16) uint8_t el[4][0x40];
    g_el = el;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(el, sizeof el);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, el, sizeof el);
        lab::putp(self, 0xAEC, vt.slot);
        for (auto& e : el) lab::put32(e, 0x3C, c.rng.below(6));    // ids 0..5, so duplicates and misses are both common
        g_count = c.rng.below(5);
        const int32_t id = (int32_t)c.rng.below(7);
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)run([&] { return original(self, id); }); }, [&] { return (uint32_t)(uintptr_t)run([&] { return h2::impl::ZEngineDataBase_GetMaterialDesc(self, nullptr, id); }); });
    }
}

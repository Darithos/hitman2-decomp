// Differential test: ZSaveGame_AddRefTabRaw_0042AE70 (0x0042AE70) against the original code, with mock vtables for the save object and the table.
#include "lab.h"
#include "../../src/game/ZSaveGame_AddRefTabRaw_0042AE70.cpp"

namespace {
// The table's slot 21 hands out a finite scripted list of items (the cookie value is logged, not its address); slot 18 fills the cookie.
std::vector<uint32_t> g_items;
size_t g_itemPos = 0;
void __fastcall Slot18(void* self, void*, uint32_t* cookie) { lab::rec(18, self); *cookie = lab::ret32(); }
uint32_t __fastcall Slot21(void* self, void*, uint32_t* cookie) {
    lab::rec(21, self, *cookie);
    return g_itemPos < g_items.size() ? g_items[g_itemPos++] : 0u;
}
} // namespace

LAB_TEST(0x0042AE70, 114, ZSaveGame_AddRefTabRaw_0042AE70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042AE70;
    lab::MockVT vtSave, vtTab;
    vtSave.set(3, (void*)&lab::MockVoid<3, uint32_t>::fn);
    vtSave.set(4, (void*)&lab::MockVoid<4, uint32_t, uint32_t>::fn);
    vtTab.set(5, (void*)&lab::MockU32<5>::fn);
    vtTab.set(6, (void*)&lab::MockU32<6>::fn);
    vtTab.set(18, (void*)&Slot18);
    vtTab.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0x40], tab[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::putp(self, 0, vtSave.slot);
        lab::putp(tab, 0, vtTab.slot);
        const uint32_t seed = c.rng.u32();
        const uint32_t n = c.rng.below(6);                          // 0 .. 5 items
        // Both() runs the original, then ours, each starting from the same position in the item list
        auto runOrig = [&] { g_itemPos = 0; return original(self, tab); };
        auto runMine = [&] { g_itemPos = 0; return h2::impl::ZSaveGame_AddRefTabRaw_0042AE70(self, nullptr, tab); };
        g_items.clear();
        for (uint32_t k = 0; k < n; ++k) g_items.push_back(1 + c.rng.below(0xFFFFFFF0u));
        lab::Both(c, sc, seed, runOrig, runMine);
    }
}

// Differential test: ZSaveGame_AddRefTabRaw_0042AEF0 (0x0042AEF0) against the original code, with mock vtables for the save object and the table.
#include "lab.h"
#include "../../src/game/ZSaveGame_AddRefTabRaw_0042AEF0.cpp"

namespace {
// Slot 20 writes the cookie (non-zero for a scripted number of calls, then zero) and returns a random value; slot 18 fills the cookie with random values.
// The cookie is 12 bytes (the original's frame is `sub esp,0xC`); like the real iterators both slots write all three dwords, which is what exposed a 2-dword local
// in the reimplementation (it overwrote the stack cookie in the game).
size_t g_cookieCalls = 0, g_cookieLimit = 0;
void __fastcall Slot18(void* self, void*, uint32_t* cookie) { lab::rec(18, self); cookie[0] = lab::ret32(); cookie[1] = lab::ret32(); cookie[2] = lab::ret32(); }
uint32_t __fastcall Slot20(void* self, void*, uint32_t* cookie) {
    lab::rec(20, self);
    cookie[0] = (g_cookieCalls++ < g_cookieLimit) ? (1u + (lab::ret32() & 0xFFFFFF)) : 0u;
    cookie[1] = lab::ret32();
    cookie[2] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042AEF0, 100, ZSaveGame_AddRefTabRaw_0042AEF0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042AEF0;
    lab::MockVT vtSave, vtTab;
    vtSave.set(3, (void*)&lab::MockVoid<3, uint32_t>::fn);
    vtTab.set(5, (void*)&lab::MockU32<5>::fn);
    vtTab.set(18, (void*)&Slot18);
    vtTab.set(20, (void*)&Slot20);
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
        const uint32_t limit = c.rng.below(6);                      // slot 20 reports 0 .. 5 further links
        auto runOrig = [&] { g_cookieCalls = 0; g_cookieLimit = limit; return original(self, tab); };
        auto runMine = [&] { g_cookieCalls = 0; g_cookieLimit = limit; return h2::impl::ZSaveGame_AddRefTabRaw_0042AEF0(self, nullptr, tab); };
        lab::Both(c, sc, seed, runOrig, runMine);
    }
}

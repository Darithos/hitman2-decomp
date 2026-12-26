// Differential test: ZLoadGame_GetRefTabRaw_0042BB80 (0x0042BB80) against the original code: virtual calls only.
//   tab (an arbitrary object with its own mock vtable): slot 3 (no args; also restarts the scripted sequence) and slot 1 (ONE stack arg, RET 4: logs the value it receives).
//   this: slot 5 (RET 4, ONE stack arg = a pointer to a 4-byte slot of the caller's stack: first call = the count (0..5, 0 = the empty path), later calls = a random value).
//   The mock for slot 5 WRITES through the pointer, so the post-state of the reimplementation shows whether it passed the right pointers; the log shows the value that reaches tab.vf1.
//   EAX = the count (full 32 bits compared).
#include "lab.h"
#include "../../src/game/ZLoadGame_GetRefTabRaw_0042BB80.cpp"

namespace {
bool g_first = false;
void __fastcall M3(void* self, void*) { lab::rec(3, self); g_first = true; }
uint32_t __fastcall M5(void* self, void*, uint32_t* p) {                 // reads a dword from the stream into *p
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    if (g_first) { g_first = false; *p = (r >> 3) % 6; }                  // the count
    else *p = lab::ret32();                                               // a value
    return lab::ret32();
}
uint32_t __fastcall M1(void* self, void*, uint32_t v) { lab::rec(1, self, v); return lab::ret32(); }
}

LAB_TEST(0x0042BB80, 79, ZLoadGame_GetRefTabRaw_0042BB80) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042BB80;
    lab::MockVT vtSelf, vtTab;
    vtSelf.set(5, (void*)&M5);
    vtTab.set(3, (void*)&M3);
    vtTab.set(1, (void*)&M1);
    alignas(16) uint8_t self[0x40], tab[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(tab, 0, vtTab.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, tab); }, [&] { return h2::impl::ZLoadGame_GetRefTabRaw_0042BB80(self, nullptr, tab); });
    }
}

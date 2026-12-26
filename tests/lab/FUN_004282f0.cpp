// Differential test: FUN_004282f0 (0x004282F0) against the original code (__thiscall, one argument, RET 4). One virtual call through the object at this+0x8: slot 1 (call [vt+4], no stack
// argument), a NAKED mock that logs ECX and its entry EAX (= the vtable pointer) and returns the entry EAX unchanged (like a callee that never writes EAX: the index is then the vtable pointer
// AND the mask), with only AL replaced, or random; it also sometimes swaps this->8 to a second object (the original re-reads the field and the mask at +0x10 after the call). The mask is kept
// small so the store lands inside the table block; the table block and the post-state are compared, and the full EAX.
#include "lab.h"
#include "../../src/engine/FUN_004282f0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_obj2 = nullptr;
uint32_t __cdecl H1(uint32_t eaxIn, void* self) {
    lab::rec(1, self, eaxIn);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_self, 8, g_obj2);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M1() { __asm { push ecx
                                      push eax
                                      call H1
                                      add  esp, 8
                                      ret } }
}

LAB_TEST(0x004282F0, 33, FUN_004282f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004282F0;
    lab::MockVT ovt;
    ovt.set(1, (void*)&M1);
    alignas(16) uint8_t self[0x40], obj[0x40], obj2[0x40], tbl[0x400];
    g_self = self; g_obj2 = obj2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(obj2, sizeof obj2);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, obj2, sizeof obj2);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(obj2, 0, ovt.slot);
        lab::put32(obj, 0x10, c.rng.u32() & 0xFF);                      // the mask: indices 0..255 stay inside the 1 KB table
        lab::put32(obj2, 0x10, c.rng.u32() & 0x7F);
        lab::putp(self, 8, obj);
        lab::putp(self, 0xC, tbl);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_004282f0(self, nullptr, a1); });
    }
}

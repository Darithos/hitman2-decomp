// Differential test: FUN_005cb8a0 (0x005CB8A0) against the original code (__thiscall, no stack argument, plain RET): o = [this+0x14]; o == 0 -> return (EAX unchanged = the caller's EAX, `entryEax`);
// else o->vf0(1) (call [vt+0], one argument = 1, RET 4). The slot-0 target is a NAKED mock that sometimes returns WITHOUT writing EAX (the vtable pointer the original had in EAX), sometimes writes only
// AL, sometimes all of EAX; the entry EAX and the argument are logged. The original is called through lab::EaxThunk with a random K (also passed as `entryEax`); all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005cb8a0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl HK0(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M0() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      push 0
                                      call HK0
                                      add  esp, 16
                                      ret  4 } }
} // namespace

LAB_TEST(0x005CB8A0, 14, FUN_005cb8a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005CB8A0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x40], owned[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owned, sizeof owned);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owned, sizeof owned);
        lab::putp(owned, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x14, 0u); else lab::putp(self, 0x14, owned);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005cb8a0(self, k); });
    }
}

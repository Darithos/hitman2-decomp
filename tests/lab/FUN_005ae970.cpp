// Differential test: FUN_005ae970 (0x005AE970): `if ([this+0x1C]) { vcall slot 0 (arg 1); [this+0x1C] = 0 }`. EAX is the caller's EAX when the pointer is null (the original is entered through
// lab::EaxThunk, the same value goes in as `entryEax`), else the virtual call's result. The slot-0 mock is NAKED and, like real callees, sometimes returns without writing EAX, sometimes
// writes only AL, sometimes all of EAX; its entry EAX (the vtable pointer) is logged, so a missing preload shows up. Full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ae970.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M0() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      push 0
                                      call H
                                      add  esp, 16
                                      ret  4 } }
} // namespace

LAB_TEST(0x005AE970, 25, FUN_005ae970) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005AE970);
    const Fn original = th.as<Fn>();
    lab::MockVT vtOwned;
    vtOwned.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t owned[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owned, sizeof owned);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owned, sizeof owned);
        lab::putp(owned, 0, vtOwned.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x1C, 0); else lab::putp(self, 0x1C, owned);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ae970(self, k); });
    }
}

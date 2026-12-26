// Differential test: FUN_005fa6a0 (0x005FA6A0, __thiscall, one pointer argument, RET 4) against the original code. this = settings record (fields at odd offsets), a = parameter block,
// [this+0x21] = optional sub-object (null or a block whose byte +0x47 is written twice). Slots 21 / 22 are NAKED mocks (pop 0: the original pushes nothing) that sometimes return
// without writing EAX, sometimes write only AL, sometimes all of EAX; the entry EAX is logged, so a missing preload shows up. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005fa6a0.cpp"

namespace {
uint32_t Fa6PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl Fa6H(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return Fa6PartialEax(eaxIn);
}
__declspec(naked) void Fa6M21() { __asm { push ecx
                                          push eax
                                          push 21
                                          call Fa6H
                                          add  esp, 12
                                          ret } }
__declspec(naked) void Fa6M22() { __asm { push ecx
                                          push eax
                                          push 22
                                          call Fa6H
                                          add  esp, 12
                                          ret } }
} // namespace

LAB_TEST(0x005FA6A0, 130, FUN_005fa6a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005FA6A0;
    lab::MockVT vt;
    vt.set(21, (void*)&Fa6M21);
    vt.set(22, (void*)&Fa6M22);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t a[0x40];
    alignas(16) uint8_t sub[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(sub, sizeof sub);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, sub, sizeof sub);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::putp(self, 0x21, nullptr); else lab::putp(self, 0x21, sub);
        if (c.rng.below(3) == 0) lab::put32(a, 0x18, 0);                      // [a+0x18] == 0
        if (c.rng.below(3) == 0) lab::put32(a, 0x0c, 0);                      // [a+0x0c] == 0
        if (c.rng.below(3) == 0) self[0x65] = 0;                              // flag == 0
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, a); }, [&] { return h2::impl::FUN_005fa6a0(self, nullptr, a); });
    }
}

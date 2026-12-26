// Differential test: FUN_005cb130 (0x005CB130) against the original code (__thiscall, three stack arguments, RET 0xC): [this+0xBC] = (uint8_t)a2 ; [this+0xB8] = a3 ; this->vf2(a1) ; EAX = (callee EAX
// & 0xFFFFFF00) | 1. The slot-2 target (0x005CB160, RET 4, one argument) is a NAKED mock that, like real callees, sometimes returns WITHOUT writing EAX (the vtable pointer the original had in EAX),
// sometimes writes only AL, sometimes all of EAX; the entry EAX is logged as well, so a missing preload in the reimplementation shows up in the log. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005cb130.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl HK2(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M2() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      push 2
                                      call HK2
                                      add  esp, 16
                                      ret  4 } }
} // namespace

LAB_TEST(0x005CB130, 35, FUN_005cb130) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005CB130;
    lab::MockVT vt;
    vt.set(2, (void*)&M2);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_005cb130(self, nullptr, a1, a2, a3); });
    }
}

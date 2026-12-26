// Differential test: FUN_005fa2c0 (0x005FA2C0): `mov eax,[ecx] ; call [eax+0x24] ; mov al,1 ; ret`. Slot 9 is a NAKED mock (no stack argument, plain RET) that, like the real targets (one is a
// bare `ret`), sometimes returns without writing EAX, sometimes writes only AL, sometimes all of EAX; its entry EAX (the vtable pointer) is logged. The original's EAX is
// (r & 0xFFFFFF00) | 1, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005fa2c0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M9() { __asm { push ecx
                                      push eax
                                      push 9
                                      call H
                                      add  esp, 12
                                      ret } }
} // namespace

LAB_TEST(0x005FA2C0, 8, FUN_005fa2c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FA2C0;
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa2c0(self, nullptr); });
    }
}

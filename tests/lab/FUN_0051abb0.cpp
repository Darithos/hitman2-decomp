// Differential test: FUN_0051abb0 (0x0051ABB0) against the original code. The dword at the unaligned offset +0x1155 is zero on about a third of the cases (EAX = 0). Otherwise slot 71 (+0x11C,
// THREE stack arguments, RET 12: a, word [+0xFFE], 0) of `this` is a NAKED mock that logs its entry EAX (must be the dword read from +0x1155) and sometimes returns it unchanged, sometimes writes
// only AL, sometimes a full random EAX. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_0051abb0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H3(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a0, uint32_t a1, uint32_t a2) {
    lab::rec(slot, self, a0, a1, a2, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M71() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push ecx
                                       push eax
                                       push 71
                                       call H3
                                       add  esp, 24
                                       ret  12 } }
} // namespace

LAB_TEST(0x0051ABB0, 34, FUN_0051abb0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051ABB0;
    lab::MockVT vt;
    vt.set(71, (void*)&M71);
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x1155, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051abb0(self, nullptr); });
    }
}

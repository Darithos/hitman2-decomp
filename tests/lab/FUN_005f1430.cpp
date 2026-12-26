// Differential test: FUN_005f1430 (0x005F1430, __thiscall, no stack argument, plain RET). Globals (all declared): the two source strings at 0x0069CE74 / 0x0069CD74 (0x80 bytes each, NUL at a
// random position, sometimes none within 0x70 bytes: the second copy then runs over the first copy's area, which the original does too), the destination buffers 0x006CD074..0x006CD0F4
// (one 0x80 declaration, the two copies overlap when the second string is longer than 0x40), the dword 0x006CD134 and the byte 0x006CD138. Slot 3 (`call [vtbl+0x0C]`) and slot 43 (`call
// [vtbl+0xAC]`) are NAKED pass-through mocks (no stack argument; log entry EAX / ECX; return the entry EAX unchanged / only AL replaced / random), so the full EAX of both paths
// (vf3's result when its AL is 0, else (vf43's result & ~0xFF) | 1) is compared.
#include "lab.h"
#include "../../src/engine/FUN_005f1430.cpp"

namespace {
uint32_t __cdecl N5f1430_H(uint32_t slot, uint32_t eaxIn, void* ecxIn) {
    lab::rec(slot, ecxIn, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;                           // AL == 0
        default: return lab::ret32();
    }
}
__declspec(naked) void N5f1430_M3() { __asm { push ecx
                                              push eax
                                              push 3
                                              call N5f1430_H
                                              add  esp, 12
                                              ret } }
__declspec(naked) void N5f1430_M43() { __asm { push ecx
                                               push eax
                                               push 43
                                               call N5f1430_H
                                               add  esp, 12
                                               ret } }
} // namespace

LAB_TEST(0x005F1430, 85, FUN_005f1430) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F1430;
    lab::MockVT vt;
    vt.set(3, (void*)&N5f1430_M3);
    vt.set(43, (void*)&N5f1430_M43);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0069CE74, 0x80);
    sc.global(0x0069CD74, 0x80);
    sc.global(0x006CD074, 0xC0);                                           // both copy targets: 0x6CD074.. and 0x6CD0B4.. (+0x72 max)
    sc.global(0x006CD134, 8);                                           // dword 0x6CD134 and byte 0x6CD138
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        // source strings: make sure they contain no NUL before the chosen terminator
        for (uint32_t base : {0x0069CE74u, 0x0069CD74u}) {
            const uint32_t len = c.rng.below(0x72);                     // 0..0x71, terminator at `len`
            for (uint32_t k = 0; k < 0x80; ++k) {
                uint8_t b = (uint8_t)(c.rng.u32() | 1u);                // non-zero
                if (k == len) b = 0;
                sc.setG<uint8_t>(base + k, b);
            }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f1430(self, nullptr); });
    }
}

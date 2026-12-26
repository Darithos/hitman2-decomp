// Differential test: ZHITMAN2_vf395 (0x0051F380) against the original code; the full EAX is compared (the original ends with `mov al,1`, so bits 8..31 are whatever the last call left).
// Both virtual methods are mocked with NAKED pass-throughs: slot 341 (no stack arguments, RET 0) and slot 338 (one stack argument, RET 4). Each logs this, its arguments and the EAX it is
// entered with (the original enters slot 341 with the vtable pointer and slot 338 with the slot-341 result) and then either returns with EAX untouched (a bare ret), writes only AL, or writes
// a full random EAX, like the real methods can. A reimplementation that does not preload EAX returns the wrong bits 8..31 and logs different entry EAX values.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf395.cpp"

namespace {
uint32_t pick(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                      // returns without writing EAX
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // writes only AL
    default: return lab::ret32();                                              // writes all of EAX
    }
}
uint32_t __cdecl H341(void* ecxv, uint32_t eaxIn) {
    lab::rec(341, ecxv, eaxIn);
    return pick(eaxIn);
}
uint32_t __cdecl H338(void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(338, ecxv, a1, eaxIn);
    return pick(eaxIn);
}
__declspec(naked) void M341() {             // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H341
        add  esp, 8
        ret
    }
}
__declspec(naked) void M338() {             // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H338
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0051F380, 29, ZHITMAN2_vf395) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051F380;
    lab::MockVT vt;
    vt.set(341, (void*)&M341);
    vt.set(338, (void*)&M338);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32(), e = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d, e); }, [&] { return h2::impl::ZHITMAN2_vf395(self, nullptr, a, b, d, e); });
    }
}

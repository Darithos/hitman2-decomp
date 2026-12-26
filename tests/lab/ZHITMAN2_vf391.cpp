// Differential test: ZHITMAN2_vf391 (0x0051F670) against the original code; the full EAX is compared (the original ends with `mov al,1`, so bits 8..31 are whatever the slot-341 call left).
// The virtual method called is slot 341 (no stack arguments, RET 0; in the real exe 0x0045C170, which never writes EAX). Its mock is a NAKED pass-through that logs this and the EAX it is entered
// with (the original enters it with EAX = the vtable pointer) and then either returns with EAX untouched (a bare ret), writes only AL, or writes a full random EAX. A reimplementation that does
// not preload EAX with the vtable pointer returns the wrong bits 8..31 on the first kind and logs a different entry EAX.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf391.cpp"

namespace {
uint32_t __cdecl H341(void* ecxv, uint32_t eaxIn) {
    lab::rec(341, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                      // returns without writing EAX
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // writes only AL
    default: return lab::ret32();                                              // writes all of EAX
    }
}
__declspec(naked) void M341() {             // __thiscall, no stack arguments, RET 0: calls H341(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call H341
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0051F670, 13, ZHITMAN2_vf391) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051F670;
    lab::MockVT vt;
    vt.set(341, (void*)&M341);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32(), e = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d, e); }, [&] { return h2::impl::ZHITMAN2_vf391(self, nullptr, a, b, d, e); });
    }
}

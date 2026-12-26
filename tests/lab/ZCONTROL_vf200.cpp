// Differential test: ZCONTROL_vf200 (0x004BFCC0) against the original code. The FULL 32-bit EAX is compared: the original ends with `mov al,1`, so bits 8..31 are the EAX
// vf186 left. Slot 186 (no stack arguments, plain `ret`) is a NAKED EAX pass-through mock, like the real targets (`cmp [esi+0x70],0x20 ; je ret`): about a quarter of the
// calls return WITHOUT writing EAX (the caller's EAX comes back = the vtable pointer in the original), a quarter write only AL, a quarter only AX, the rest a full scripted
// EAX. The EAX the caller had at the call is logged, so a wrong preload shows up in the log AND in the result. The vtable pointer is the MockVT block, the same in both runs.
#include "lab.h"
#include "../../src/ui/ZCONTROL_vf200.cpp"

namespace {
uint32_t __cdecl H186(void* self, uint32_t eaxIn) {
    lab::rec(186, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0:  return eaxIn;                                                         // bare ret: EAX untouched
        case 1:  return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // AL only
        case 2:  return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);              // AX only
        default: return lab::ret32();                                                  // full EAX
    }
}
__declspec(naked) void M186() {         // __thiscall, no stack arguments (RET 0): calls H186(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call H186
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004BFCC0, 13, ZCONTROL_vf200) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BFCC0;
    lab::MockVT vt;
    vt.set(186, (void*)&M186);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZCONTROL_vf200(self, nullptr, a, b); });
    }
}

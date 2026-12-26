// Differential test: FUN_005f47e0 (0x005F47E0, __thiscall, six stack arguments, RET 0x18). The interface at this+0x63CA is a block whose mock vtable slot 11 (`call [vtbl+0x2C]`, COM-style: ECX =
// the vtable, o + 7 arguments on the stack, RET 0x20) is a NAKED pass-through mock (logs entry EAX = o, ECX and all eight stack dwords; returns the entry EAX unchanged / zero / random).
// The direct callee 0x005FC2E0 (site 0x005F4817: ECX = the result, EDX = 0x0069DA14, plain RET, no stack argument) is a NAKED pass-through mock logging ECX / EDX / entry EAX and returning the
// entry EAX unchanged / only AL replaced / random, so the upper 24 bits of the function's EAX (`xor al,al` leaves them) are compared, plus the `mov al,1` path (r == 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f47e0.cpp"

namespace {
uint32_t __cdecl N5f47e0_H11(uint32_t eaxIn, uint32_t ecxIn, const uint32_t* a) {
    lab::rec(11, (void*)ecxIn, eaxIn, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N5f47e0_M11() { __asm { lea  edx, [esp + 4]
                                               push edx
                                               push ecx
                                               push eax
                                               call N5f47e0_H11
                                               add  esp, 12
                                               ret  0x20 } }
uint32_t __cdecl N5f47e0_HC2E0(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x005FC2E0, (void*)ecxIn, edxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N5f47e0_MC2E0() { __asm { push edx
                                                 push ecx
                                                 push eax
                                                 call N5f47e0_HC2E0
                                                 add  esp, 12
                                                 ret } }
} // namespace

LAB_TEST(0x005F47E0, 70, FUN_005f47e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005F47E0;
    lab::CallMocks cm;
    cm.mock(0x005FC2E0, (void*)&N5f47e0_MC2E0);
    cm.sites({0x005F4817});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(11, (void*)&N5f47e0_M11);
    alignas(16) uint8_t self[0x6500];
    alignas(16) uint8_t iface[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(iface, sizeof iface);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, iface, sizeof iface);
        lab::putp(iface, 0, vt.slot);
        lab::putp(self, 0x63CA, iface);
        uint32_t a[6];
        for (auto& v : a) v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5]); },
                  [&] { return h2::impl::FUN_005f47e0(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5]); });
    }
}

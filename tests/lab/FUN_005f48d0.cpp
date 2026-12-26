// Differential test: FUN_005f48d0 (0x005F48D0, __thiscall, one stack argument, RET 4). `this` has a mock vtable (slot 11: MockVoid, one argument). The interface at this+0x63CA is a block whose
// mock vtable has the COM-style slots 13 (`call [vtbl+0x34]`: o + 1 argument, RET 8) and 12 (`call [vtbl+0x30]`: o + 3 arguments, RET 0x10) as NAKED pass-through mocks (they log entry EAX and the
// stack dwords; ECX is not logged because on the second call the original passes the junk the first callee left in it; they return the entry EAX unchanged / zero / random). The direct callee
// 0x005FC2E0 (site 0x005F4920, ECX = result, EDX = 0x0069DA38, plain RET) is a NAKED pass-through mock logging ECX / EDX / entry EAX. a1's low byte is zero or non-zero (upper bytes random).
// Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f48d0.cpp"

namespace {
uint32_t __cdecl N5f48d0_H(uint32_t slot, uint32_t eaxIn, const uint32_t* a, uint32_t n) {
    lab::rec(slot, nullptr, eaxIn);
    for (uint32_t i = 0; i < n; ++i) lab::g_env.log.push_back(a[i]);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N5f48d0_M13() { __asm { lea  edx, [esp + 4]
                                               push 2
                                               push edx
                                               push eax
                                               push 13
                                               call N5f48d0_H
                                               add  esp, 16
                                               ret  8 } }
__declspec(naked) void N5f48d0_M12() { __asm { lea  edx, [esp + 4]
                                               push 4
                                               push edx
                                               push eax
                                               push 12
                                               call N5f48d0_H
                                               add  esp, 16
                                               ret  0x10 } }
uint32_t __cdecl N5f48d0_HC2E0(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x005FC2E0, (void*)ecxIn, edxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N5f48d0_MC2E0() { __asm { push edx
                                                 push ecx
                                                 push eax
                                                 call N5f48d0_HC2E0
                                                 add  esp, 12
                                                 ret } }
} // namespace

LAB_TEST(0x005F48D0, 88, FUN_005f48d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F48D0;
    lab::CallMocks cm;
    cm.mock(0x005FC2E0, (void*)&N5f48d0_MC2E0);
    cm.sites({0x005F4920});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtO;
    vtSelf.set(11, (void*)&lab::MockVoid<11, uint32_t>::fn);
    vtO.set(13, (void*)&N5f48d0_M13);
    vtO.set(12, (void*)&N5f48d0_M12);
    alignas(16) uint8_t self[0x6500];
    alignas(16) uint8_t iface[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(iface, sizeof iface);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, iface, sizeof iface);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(iface, 0, vtO.slot);
        lab::putp(self, 0x63CA, iface);
        uint32_t a1 = c.rng.u32();
        if (c.rng.below(3) == 0) a1 &= 0xFFFFFF00u;                 // low byte zero
        else if ((a1 & 0xFF) == 0) a1 |= 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f48d0(self, nullptr, a1); });
    }
}

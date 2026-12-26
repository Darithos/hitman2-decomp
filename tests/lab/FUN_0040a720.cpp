// Differential test: FUN_0040a720 (0x0040A720, __thiscall, no stack argument, plain RET). 0x004029D0 (__cdecl, 1 arg, plain RET) is mocked by a NAKED pass-through (entry EAX = its argument; returns
// it / AL replaced / random) at both call sites; the enumerator at this+0x11 has a mock vtable: slot 18 fills the 12-byte buffer, slot 20 (one arg) is a NAKED EAX pass-through that logs a
// buffer checksum and refills the buffer (first dword zero a third of the time) and returns the entry EAX / AL replaced / zero / random, slot 0 (deleting destructor, one arg = 1) is a NAKED
// pass-through. this+8 and this+0x11 are null in a quarter of the cases each. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040a720.cpp"

namespace {
uint32_t TA720_Pick(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl TA720_HFree(uint32_t eaxIn, uint32_t p) {
    lab::rec(0x004029D0, nullptr, p, eaxIn);
    return TA720_Pick(eaxIn);
}
__declspec(naked) void TA720_MFree() { __asm { push dword ptr [esp + 4]
                                              push eax
                                              call TA720_HFree
                                              add  esp, 8
                                              ret } }
uint32_t __fastcall TA720_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl TA720_H20(uint32_t eaxIn, void* self, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(20, self, h, eaxIn);
    const uint32_t z = lab::ret32();
    lab::put32(buf, 0, (z % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(buf, 4, lab::ret32());
    lab::put32(buf, 8, lab::ret32());
    return TA720_Pick(eaxIn);
}
__declspec(naked) void TA720_M20() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call TA720_H20
                                            add  esp, 12
                                            ret  4 } }
uint32_t __cdecl TA720_H0(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(0, self, a, eaxIn);
    return TA720_Pick(eaxIn);
}
__declspec(naked) void TA720_M0() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call TA720_H0
                                           add  esp, 12
                                           ret  4 } }
} // namespace

LAB_TEST(0x0040A720, 116, FUN_0040a720) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040A720;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&TA720_MFree);
    cm.sites({0x0040A72E, 0x0040A765});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtEn;
    vtEn.set(0, (void*)&TA720_M0);
    vtEn.set(18, (void*)&TA720_En18);
    vtEn.set(20, (void*)&TA720_M20);
    alignas(16) uint8_t self[0x40], en[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::putp(en, 0, vtEn.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0);
        lab::putp(self, 0x11, c.rng.below(4) == 0 ? nullptr : (void*)en);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040a720(self, nullptr); });
    }
}

// Differential test: FUN_005f4350 (0x005F4350, __thiscall, no stack argument, plain RET). Two COM-style interface pointers at this+0xA278 / this+0xA274 (ECX = the object's vtable,
// the object is the single stack argument, the callee pops it: stdcall). The COM slots 18 and 2 are NAKED mocks that log their entry EAX / ECX / argument and return the entry EAX
// unchanged / with only AL replaced / random, so the full EAX (the Release result of this+0xA274, or 0) shows that the thunks preload EAX like the original.
// Each pointer is null or an object about half of the time; both fields must be cleared.
#include "lab.h"
#include "../../src/engine/FUN_005f4350.cpp"

namespace {
uint32_t __cdecl N4350_H(uint32_t slot, uint32_t eaxIn, uint32_t /*ecxIn*/, uint32_t a) {
    lab::rec(slot, nullptr, a, eaxIn);   // ECX not logged: at the middle call (this+0xA278 Release) the original passes the junk left by the previous callee (it uses EDX there)
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N4350_M18() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             push 18
                                             call N4350_H
                                             add  esp, 16
                                             ret  4 } }
__declspec(naked) void N4350_M2() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            push 2
                                            call N4350_H
                                            add  esp, 16
                                            ret  4 } }
} // namespace

LAB_TEST(0x005F4350, 69, FUN_005f4350) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F4350;
    lab::MockVT vt;
    vt.set(18, (void*)&N4350_M18);
    vt.set(2, (void*)&N4350_M2);
    alignas(16) uint8_t self[0xA300];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        lab::put32(self, 0xA278, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)objA);
        lab::put32(self, 0xA274, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)objB);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f4350(self, nullptr); });
    }
}

// Differential test: ZInputActions_GetActionValue (0x00409470) against the original code, with mock vtable slots 20 (0x50) and 30 (0x78), both __thiscall RET 4 (the real targets
// 0x00409060 and 0x00409490). Both mocks are NAKED EAX pass-throughs (slot 30 often returns the EAX it was called with, like 0x00409490's `xor al,al` paths). Full EAX compared.
#include "lab.h"
#include "../../src/engine/ZInputActions_GetActionValue.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, self, a);
    return Leak(eaxIn);
}
__declspec(naked) void M20() {          // __thiscall, one stack argument, RET 4
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 20
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
__declspec(naked) void M30() {
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 30
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
} // namespace

LAB_TEST(0x00409470, 27, ZInputActions_GetActionValue) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00409470;
    lab::MockVT vt;
    vt.set(20, (void*)&M20);
    vt.set(30, (void*)&M30);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const void* name = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZInputActions_GetActionValue(self, nullptr, name); });
    }
}

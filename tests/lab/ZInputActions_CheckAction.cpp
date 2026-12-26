// Differential test: ZInputActions_CheckAction (0x004092E0) against the original code, with mock vtable slots 20 (0x50, __thiscall RET 4) and 11 (0x2C, __thiscall RET 8: the real target
// 0x004093A0). Both mocks are NAKED EAX pass-throughs; slot 11 often returns the EAX it was called with, like the real target's `xor al,al` paths. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/ZInputActions_CheckAction.cpp"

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
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(id, self, a, b);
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
__declspec(naked) void M11() {          // __thiscall, two stack arguments, RET 8
    __asm {
        push edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        push 11
        call H2
        add  esp, 20
        pop  edx
        ret  8
    }
}
} // namespace

LAB_TEST(0x004092E0, 29, ZInputActions_CheckAction) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, void*);
    const Fn original = (Fn)0x004092E0;
    lab::MockVT vt;
    vt.set(20, (void*)&M20);
    vt.set(11, (void*)&M11);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const void* name = (const void*)(uintptr_t)c.rng.u32();
        void* unused = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, unused); }, [&] { return h2::impl::ZInputActions_CheckAction(self, nullptr, name, unused); });
    }
}

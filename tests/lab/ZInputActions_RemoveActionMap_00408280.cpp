// Differential test: ZInputActions_RemoveActionMap_00408280 (0x00408280) against the original code, with mock vtable slots 22 (0x58, the lookup, __thiscall RET 4; zero in ~1/4 of the calls) and
// 4 (0x10, the real target 0x00408230, __thiscall RET 4). Both mocks are NAKED EAX pass-throughs; slot 4 often returns the EAX it was called with (= the found pointer), like the real
// target when the reference count stays above zero. The FULL EAX is compared.
#include "lab.h"
#include "../../src/engine/ZInputActions_RemoveActionMap_00408280.cpp"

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
    if (id == 22 && (lab::ret32() & 3) == 0) return 0u;           // the lookup fails
    return Leak(eaxIn);
}
__declspec(naked) void M22() {          // __thiscall, one stack argument, RET 4
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 22
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
__declspec(naked) void M4() {
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 4
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
} // namespace

LAB_TEST(0x00408280, 31, ZInputActions_RemoveActionMap_00408280) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00408280;
    lab::MockVT vt;
    vt.set(22, (void*)&M22);
    vt.set(4, (void*)&M4);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const void* name = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZInputActions_RemoveActionMap_00408280(self, nullptr, name); });
    }
}

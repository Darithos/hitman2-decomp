// Differential test: ZInputActions_CheckAction_00409430 (0x00409430) against the original code. The direct callee 0x0040B8B0 (the real action check, thiscall RET 0, ECX = action; called
// at 0x0040945F) is a NAKED EAX pass-through mock (it often returns the EAX it was called with, i.e. `this`, like the real callee's `xor al,al` paths). Branch fields: action null / non-null,
// [this+0x1214] zero / non-zero, a2 zero / non-zero (the original stores its return address into the a2 slot when it is 0: dead, the full EAX must still match). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZInputActions_CheckAction_00409430.cpp"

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
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    return Leak(eaxIn);
}
__declspec(naked) void MCheck() {               // __thiscall, no stack argument, RET 0
    __asm {
        push edx
        push eax
        push ecx
        push 0x0040B8B0
        call H0
        add  esp, 12
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x00409430, 56, ZInputActions_CheckAction_00409430) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00409430;
    lab::CallMocks cm;
    cm.mock(0x0040B8B0, (void*)&MCheck);
    cm.sites({0x0040945F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1240];
    alignas(16) uint8_t action[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(action, sizeof action);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, action, sizeof action);
        if (c.rng.below(3) == 0) lab::put32(self, 0x1214, 0);
        void* a1 = c.rng.below(5) == 0 ? nullptr : (void*)action;
        void* a2 = c.rng.below(3) == 0 ? nullptr : (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZInputActions_CheckAction_00409430(self, nullptr, a1, a2); });
    }
}

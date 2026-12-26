// Differential test: FUN_00493DA0 (0x00493DA0, RET 8) against the original code: `mov edx,[esp+8]; mov eax,[ecx]; push edx; call [eax+0x84]; ret 8`.
// Slot 33 of the mock vtable is a NAKED mock (RET 4) that logs ECX, its stack argument, EDX and its ENTRY EAX (the vtable pointer in both runs), and returns the entry EAX unchanged /
// with only AL replaced / a random value, so a missing EAX preload in the reimplementation shows up in the call log and in the full-EAX compare. The first stack argument is random
// and must not reach the callee.
#include "lab.h"
#include "../../src/engine/FUN_00493da0.cpp"

namespace {
uint32_t __cdecl H33(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
    lab::rec(33, self, a, edxIn);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M33() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H33
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00493DA0, 16, FUN_00493da0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00493DA0;
    lab::MockVT vt;
    vt.set(33, (void*)&M33);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00493da0(self, nullptr, a1, a2); });
    }
}

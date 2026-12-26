// Differential test: ZActionMap_GetActionValue (0x0040A440) against the original code, with mock vtable slots 5 and 8 (both real targets are __thiscall, RET 4).
// Both mocks are NAKED EAX pass-throughs like the real targets: sometimes they return the EAX they were called with (slot 8, 0x0040A460, does that on its `xor al,al` paths), sometimes
// only AL changes, sometimes a full EAX. The full EAX is compared, so the result only matches when the reimplementation preloads ECX/EAX/the argument like the original.
#include "lab.h"
#include "../../src/engine/ZActionMap_GetActionValue.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                                    // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);           // only AL written
        case 2: return lab::ret32() & 0xFFFFFF00u;                               // AL = 0, upper bits scripted
        default: return lab::ret32();                                            // full EAX
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, self, a);
    return Leak(eaxIn);
}
__declspec(naked) void M5() {       // __thiscall, one stack argument, RET 4
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 5
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
__declspec(naked) void M8() {
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 8
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
} // namespace

LAB_TEST(0x0040A440, 27, ZActionMap_GetActionValue) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0040A440;
    lab::MockVT vt;
    vt.set(5, (void*)&M5);
    vt.set(8, (void*)&M8);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const void* name = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZActionMap_GetActionValue(self, nullptr, name); });
    }
}

// Differential test: FUN_005975f0 (0x005975F0, no stack argument, plain RET) against the original code. One virtual call through the object's own vtable: slot 2 with two stack arguments
// ([this+0x5B], [this+0x5F]; the target pops both: RET 8), then two field stores ([this+0x3D] = 1, byte [this+0x4E] = 0). The slot is a NAKED mock that logs its entry EAX / ECX / EDX and both
// arguments and returns a scripted EAX (often its entry EAX unchanged, or only AL replaced), so the preload (EAX = the vtable pointer, EDX = the first argument) is compared too.
#include "lab.h"
#include "../../src/engine/FUN_005975f0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H2(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t edx) { lab::rec(2, self, a, b, eaxIn, edx); return Leak(eaxIn); }
__declspec(naked) void M2() {                    // slot 2: two stack arguments (RET 8)
    __asm {
        push edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call H2
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x005975F0, 31, FUN_005975f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005975F0;
    lab::MockVT vt;
    vt.set(2, (void*)&M2);
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005975f0(self, nullptr); });
    }
}

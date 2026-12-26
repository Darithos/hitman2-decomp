// Differential test: FUN_005eeeb0 (0x005EEEB0) against the original code: `r1 = this.vf109(a, b) ; return r1 ? this.vf21(r1) : 0` (call [vt+0x1B4] with two stack arguments, real target
// 0x005EEEE0 RET 8; call [vt+0x54] with one, real target 0x005EF0E0 RET 4). Both slots are NAKED mocks that log ECX, their arguments and their entry EAX (vtable pointer for the first,
// r1 for the second) and return sometimes the EAX they were entered with, sometimes only AL replaced, sometimes a full random value (zero often, so that the r1 == 0 path is driven).
// The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005eeeb0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFF) % 4;   // small AL: zero for 1/4 of the writes (the vtable pointer in EAX is never 0)
        default: { const uint32_t x = lab::ret32(); return (x % 3 == 0) ? 0u : x; }
    }
}
uint32_t __cdecl H2(uint32_t id, uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(id, self, a, b, eaxIn);
    return Leak(eaxIn);
}
uint32_t __cdecl H1(uint32_t id, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(id, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M109() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        push 109
        call H2
        add  esp, 20
        ret  8
    }
}
__declspec(naked) void M21() { __asm push dword ptr [esp + 4] __asm push ecx __asm push eax __asm push 21 __asm call H1 __asm add esp, 16 __asm ret 4 }
} // namespace

LAB_TEST(0x005EEEB0, 45, FUN_005eeeb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005EEEB0;
    lab::MockVT vt;
    vt.set(109, (void*)&M109);
    vt.set(21, (void*)&M21);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_005eeeb0(self, nullptr, a, b); });
    }
}

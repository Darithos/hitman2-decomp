// Differential test: FUN_005b90d0 (0x005B90D0, __thiscall, one argument, RET 4, double result in ST0) against the original code: r = this.vf15(a1) (call [vtable+0x3C], one argument), return
// *(double*)r (FLD m64). Slot 15 is a NAKED EAX pass-through mock that logs ECX, the argument and its entry EAX (= the vtable pointer) and returns: the entry EAX unchanged (the original then
// loads the first 8 bytes of the vtable), the entry EAX with only AL replaced (a pointer inside the 256-aligned mock vtable), or a pointer to an element block holding a special double
// (zeros, +-1, denormals, infinities, quiet and signalling NaNs, random bits). The double is compared by its 64 BITS after the store; the x87 tag word is compared.
#include "lab.h"
#include "../../src/engine/FUN_005b90d0.cpp"

namespace {
uint32_t g_elem = 0;
uint32_t __cdecl M15_H(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(15, self, a);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xF8u);
        default: return g_elem;
    }
}
__declspec(naked) void M15() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call M15_H
        add  esp, 12
        ret  4
    }
}
// the two halves of the stored double folded into one 32-bit word (compared in full by lab::Both)
uint32_t Bits(double d) { uint32_t u[2]; memcpy(u, &d, 8); return u[0] * 0x9E3779B1u + u[1]; }
} // namespace

LAB_TEST(0x005B90D0, 15, FUN_005b90d0) {
    typedef double(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B90D0;
    static alignas(256) lab::MockVT vt;
    vt.set(15, (void*)&M15);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t elem[0x20];
    g_elem = (uint32_t)(uintptr_t)elem;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(elem, sizeof elem);
    static const uint32_t his[] = {0x00000000u, 0x80000000u, 0x3FF00000u, 0xBFF00000u, 0x00000001u, 0x7FEFFFFFu, 0x7FF80000u, 0x7FF40000u, 0xFFF40000u, 0x7FF00000u, 0xFFF00000u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, elem, sizeof elem);
        if (c.rng.below(4) != 0) lab::put32(elem, 4, his[c.rng.below(11)]);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return Bits(original(self, a1)); }, [&] { return Bits(h2::impl::FUN_005b90d0(self, nullptr, a1)); });
    }
}

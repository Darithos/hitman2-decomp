// Differential test: FUN_005b90c0 (0x005B90C0, __thiscall, one argument, RET 4, float result in ST0) against the original code: r = this.vf15(a1) (call [vtable+0x3C], one argument), return
// *(float*)r (FLD m32). Slot 15 is a NAKED EAX pass-through mock that logs ECX, the argument and its entry EAX (= the vtable pointer) and returns: the entry EAX unchanged (the original then
// loads the first dword of the vtable), the entry EAX with only AL replaced (a pointer inside the 256-aligned mock vtable), or a pointer to an element block holding a special float
// (zeros, +-1, denormals, infinities, quiet and signalling NaNs). The float is compared by its BITS after the store (the lab's float compare treats all NaNs alike); the x87 tag word is compared.
#include "lab.h"
#include "../../src/engine/FUN_005b90c0.cpp"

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
uint32_t Bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
} // namespace

LAB_TEST(0x005B90C0, 15, FUN_005b90c0) {
    typedef float(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B90C0;
    static alignas(256) lab::MockVT vt;
    vt.set(15, (void*)&M15);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t elem[0x20];
    g_elem = (uint32_t)(uintptr_t)elem;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(elem, sizeof elem);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, elem, sizeof elem);
        lab::put32(elem, 0, lab::specialF32(c.rng));
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return Bits(original(self, a1)); }, [&] { return Bits(h2::impl::FUN_005b90c0(self, nullptr, a1)); });
    }
}

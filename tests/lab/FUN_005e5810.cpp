// Differential test: FUN_005e5810 (0x005E5810) against the original code (__thiscall, no argument, plain RET).
//   m = [this+0x1C] ; if (!m) return 4 ; return m.vf2([this+4]) + 4
// m's slot 2 is a NAKED EAX pass-through mock (one stack argument, RET 4) that, like a real callee, sometimes returns without writing EAX (then the vtable pointer comes back, +4), sometimes
// writes only AL, sometimes all of EAX; it logs ECX, the argument and its entry EAX, so a missing preload in the reimplementation shows up. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e5810.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl PH(uint32_t id, uint32_t eaxIn, void* self, const uint32_t* a, int n) {
    lab::rec(id, self);
    for (int i = 0; i < n; ++i) lab::g_env.log.push_back(a[i]);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
#define PASS_MOCK(NAME, ID, N, RETN) \
    __declspec(naked) void NAME() { __asm lea edx, [esp + 4] __asm push N __asm push edx __asm push ecx __asm push eax __asm push ID __asm call PH __asm add esp, 20 __asm ret RETN }
PASS_MOCK(M2, 2, 1, 4)
}

LAB_TEST(0x005E5810, 27, FUN_005e5810) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E5810;
    lab::MockVT vt;
    vt.set(2, (void*)&M2);
    alignas(16) uint8_t self[0x40], m[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(m, sizeof m);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, m, sizeof m);
        lab::putp(m, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x1C, 0);
        else lab::putp(self, 0x1C, m);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e5810(self, nullptr); });
    }
}

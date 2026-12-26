// Differential test: FUN_005e5aa0 (0x005E5AA0) against the original code (__thiscall, one argument s, RET 4): four calls s.vf16(this), s.vf16(this+0xC), s.vf16(this+0x18), s.vf16(this+0x24),
// EAX = the last result. Slot 16 is a NAKED EAX pass-through mock (one stack argument, RET 4): it logs ECX, the argument and its entry EAX (the vtable pointer / this+0x18 / the third
// result) and returns the entry EAX unchanged / with only AL replaced / random, so a missing preload in the third or fourth call shows up. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e5aa0.cpp"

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
PASS_MOCK(M16, 16, 1, 4)
}

LAB_TEST(0x005E5AA0, 54, FUN_005e5aa0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005E5AA0;
    lab::MockVT svt;
    svt.set(16, (void*)&M16);
    alignas(16) uint8_t self[0x40], s[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(s, sizeof s);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, s, sizeof s);
        lab::putp(s, 0, svt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s); }, [&] { return h2::impl::FUN_005e5aa0(self, nullptr, s); });
    }
}

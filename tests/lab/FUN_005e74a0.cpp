// Differential test: FUN_005e74a0 (0x005E74A0) against the original code (`mov ecx,[esp+4] ; mov eax,[ecx] ; call [eax+0x28] ; ret 4`, ECX at entry is ignored): return a.vf10().
// Slot 10 is a NAKED EAX pass-through mock (no stack argument, plain RET): it logs ECX and its entry EAX (= the vtable pointer) and returns the entry EAX unchanged / with only AL replaced /
// random, so a missing preload in the reimplementation shows up. ECX at entry is a random value (not used). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e74a0.cpp"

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
PASS_MOCK(M10, 10, 0, 0)
}

LAB_TEST(0x005E74A0, 12, FUN_005e74a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005E74A0;
    lab::MockVT vt;
    vt.set(10, (void*)&M10);
    alignas(16) uint8_t a[0x20];
    lab::Scene sc;
    sc.add(a, sizeof a);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, a, sizeof a);
        lab::putp(a, 0, vt.slot);
        void* const ecx = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, a); }, [&] { return h2::impl::FUN_005e74a0(ecx, nullptr, a); });
    }
}

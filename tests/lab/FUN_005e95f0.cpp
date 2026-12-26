// Differential test: FUN_005e95f0 (0x005E95F0) against the original code. __thiscall, no stack argument, plain RET: [this] = old WORD array, [this+4] = count n; allocates 4n bytes with 0x005D4FD0
// (cdecl, mocked at 0x005E9600: returns a fixed block of the scene, which the function then fills), copies n words, frees the old array with 0x005F4400 (cdecl; a NAKED pass-through mock at 0x005E9626,
// it returns its entry EAX / AL-patched / random: the entry EAX is the loop counter) and stores 2n into [this+4]. EAX = the free mock's result in full (n = 0 skips the copy loop).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e95f0.cpp"

namespace {
alignas(16) uint8_t g_k95f0_new[128];
uint32_t __cdecl k95f0_Alloc(uint32_t n) { lab::rec(0x005D4FD0, nullptr, n); return (uint32_t)(uintptr_t)g_k95f0_new; }
uint32_t k95f0_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl k95f0_H(uint32_t eaxIn, uint32_t a) { lab::rec(0x005F4400, nullptr, eaxIn, a); return k95f0_res(eaxIn); }
__declspec(naked) void k95f0_Free() { __asm { push dword ptr [esp + 4]
                                              push eax
                                              call k95f0_H
                                              add  esp, 8
                                              ret } }
}

LAB_TEST(0x005E95F0, 69, FUN_005e95f0) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005E95F0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&k95f0_Alloc);
    cm.mock(0x005F4400, (void*)&k95f0_Free);
    cm.sites({0x005E9600, 0x005E9626});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t oldArr[64];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(oldArr, sizeof oldArr);
    sc.add(g_k95f0_new, sizeof g_k95f0_new);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, oldArr, sizeof oldArr);
        lab::fill(c.rng, g_k95f0_new, sizeof g_k95f0_new);
        lab::putp(self, 0, oldArr);
        lab::put32(self, 4, (c.rng.below(5) == 0) ? 0u : c.rng.below(33));           // 0..32 words (the old array holds 32)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e95f0(self, nullptr); });
    }
}

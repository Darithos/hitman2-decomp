// Differential test: FUN_00524980 (0x00524980, plain RET) against the original code. The victim at this+0xC has a mock vtable with FOUR slots, all NAKED pass-through mocks that log their
// entry EAX and return it unchanged / with only AL written / fully (like real callees): slot 131 (+0x20C, no stack argument), slot 115 (+0x1CC, one stack argument = 0x002003E9), slot 408
// (+0x660) and slot 9 (+0x24). The original's EAX at each call is the vtable pointer or the previous call's result, so a missing preload shows up in the log. The slot-131 mock sometimes
// re-points [this+0xC] at a second victim (the original re-reads the pointer before every call). EAX (the last result) is compared in full; byte +0x24 through the post-state.
#include "lab.h"
#include "../../src/engine/FUN_00524980.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_victim2 = nullptr;
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H131(uint32_t eaxIn, void* self) {
    lab::rec(131, self, eaxIn);
    if (lab::ret32() % 3 == 0) lab::putp(g_self, 0x0C, g_victim2);
    return Leak(eaxIn);
}
uint32_t __cdecl H115(uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(115, self, a1, eaxIn);
    const uint32_t r = Leak(eaxIn);
    return r;
}
uint32_t __cdecl H408(uint32_t eaxIn, void* self) {
    lab::rec(408, self, eaxIn);
    return Leak(eaxIn);
}
uint32_t __cdecl H9(uint32_t eaxIn, void* self) {
    lab::rec(9, self, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M131() { __asm { push ecx
                                        push eax
                                        call H131
                                        add  esp, 8
                                        ret } }
__declspec(naked) void M115() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        call H115
                                        add  esp, 12
                                        ret  4 } }
__declspec(naked) void M408() { __asm { push ecx
                                        push eax
                                        call H408
                                        add  esp, 8
                                        ret } }
__declspec(naked) void M9() { __asm { push ecx
                                      push eax
                                      call H9
                                      add  esp, 8
                                      ret } }
} // namespace

LAB_TEST(0x00524980, 59, FUN_00524980) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00524980;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t victim[0x40];
    alignas(16) uint8_t victim2[0x40];
    lab::MockVT vt;
    vt.set(131, (void*)&M131);
    vt.set(115, (void*)&M115);
    vt.set(408, (void*)&M408);
    vt.set(9, (void*)&M9);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(victim, sizeof victim);
    sc.add(victim2, sizeof victim2);
    g_self = self;
    g_victim2 = victim2;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, victim, sizeof victim);
        lab::fill(c.rng, victim2, sizeof victim2);
        lab::putp(victim, 0, vt.slot);
        lab::putp(victim2, 0, vt.slot);
        lab::putp(self, 0x0C, victim);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00524980(self, nullptr); });
    }
}

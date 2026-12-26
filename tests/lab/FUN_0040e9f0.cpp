// Differential test: FUN_0040e9f0 (0x0040E9F0) against the original code. Two virtual calls through `this`: slot 70 (a1) and slot 26 (result of the first).
// Both slots are NAKED mocks that, like real callees, sometimes return WITHOUT writing EAX, sometimes write only AL, sometimes all of EAX (the entry EAX is logged as well, so a
// missing preload in the reimplementation shows up in the call log). The original's final EAX = (r2 & 0xFFFFFF00) | (r2 != 0) is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0040e9f0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | ((x % 3 == 0) ? 0u : (x & 0xFFu)); }   // only AL written
        default: { const uint32_t x = lab::ret32(); return (x % 3 == 0) ? 0u : x; }                                    // all of EAX
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M70() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 70
                                       call H1
                                       add  esp, 16
                                       ret  4 } }
__declspec(naked) void M26() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 26
                                       call H1
                                       add  esp, 16
                                       ret  4 } }
} // namespace

LAB_TEST(0x0040E9F0, 35, FUN_0040e9f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0040E9F0;
    lab::MockVT vt;
    vt.set(70, (void*)&M70);
    vt.set(26, (void*)&M26);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0040e9f0(self, nullptr, a); });
    }
}

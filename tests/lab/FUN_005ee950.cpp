// Differential test: FUN_005ee950 (0x005EE950) against the original code. Two virtual calls through this's vtable: slot 42 (no stack argument; real target 0x005EFB80, a tail thunk)
// and slot 102 (one stack argument = this+0x4AB4, real target 0x005F0E60, RET 4). Both are NAKED mocks that log ECX, their argument and their entry EAX (a missing preload in the
// reimplementation shows up in the log) and return sometimes the EAX they were entered with, sometimes only AL replaced, sometimes a full random value. The original's final EAX =
// (second result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005ee950.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, uint32_t eaxIn, void* self) { lab::rec(id, self, eaxIn); return Leak(eaxIn); }
uint32_t __cdecl H1(uint32_t id, uint32_t eaxIn, void* self, uint32_t a) { lab::rec(id, self, a, eaxIn); return Leak(eaxIn); }
__declspec(naked) void M42() { __asm push ecx __asm push eax __asm push 42 __asm call H0 __asm add esp, 12 __asm ret }
__declspec(naked) void M102() { __asm push dword ptr [esp + 4] __asm push ecx __asm push eax __asm push 102 __asm call H1 __asm add esp, 16 __asm ret 4 }
} // namespace

LAB_TEST(0x005EE950, 32, FUN_005ee950) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EE950;
    lab::MockVT vt;
    vt.set(42, (void*)&M42);
    vt.set(102, (void*)&M102);
    static alignas(16) uint8_t self[0x4B80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ee950(self, nullptr); });
    }
}

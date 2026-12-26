// Differential test: FUN_005ee7b0 (0x005EE7B0) against the original code. Two virtual calls on embedded objects (this+0x4AB4 and this+0x4A08, each holding its own vtable pointer in its
// first dword): slot 3, no stack argument (real target 0x005ADF70, plain RET). Both slots are NAKED mocks that log ECX and their entry EAX (so a missing preload shows up in the call log)
// and return sometimes the EAX they were entered with, sometimes only AL replaced, sometimes a full random value. The final EAX (= the second call's result) is compared in full; the
// dword written at this+0x48AF (unaligned) and the byte at this+0x4876 are compared in the post-state. The two embedded vtables are distinct so the two calls cannot be confused.
#include "lab.h"
#include "../../src/engine/FUN_005ee7b0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, uint32_t eaxIn, void* self) {
    lab::rec(id, self, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void MSlot3A() { __asm push ecx __asm push eax __asm push 3 __asm call H0 __asm add esp, 12 __asm ret }
__declspec(naked) void MSlot3B() { __asm push ecx __asm push eax __asm push 0x103 __asm call H0 __asm add esp, 12 __asm ret }
} // namespace

LAB_TEST(0x005EE7B0, 52, FUN_005ee7b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EE7B0;
    lab::MockVT vtA, vtB;
    vtA.set(3, (void*)&MSlot3A);
    vtB.set(3, (void*)&MSlot3B);
    static alignas(16) uint8_t self[0x4B80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x4AB4, vtA.slot);
        lab::putp(self, 0x4A08, vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ee7b0(self, nullptr); });
    }
}

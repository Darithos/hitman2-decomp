// Differential test: FUN_005fb390 (0x005FB390) against the original code. Two optional sub-objects at this+4 / this+8, each released through virtual slot 0 (ONE stack argument, 1; the
// callee pops it). Slot 0 is a NAKED mock that, like a real callee, sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX; it logs the EAX it was
// entered with (the vtable pointer for the first call, the running EAX for the second), so a missing preload in the reimplementation shows in the log. The original is entered with a
// chosen EAX (lab::EaxThunk); all four null / non-null combinations are driven; the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005fb390.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                          // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                 // only AL written
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M0() {                      // __thiscall slot 0, ONE stack argument (RET 4), EAX pass-through
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 0
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005FB390, 31, FUN_005fb390) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005FB390);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t objA[0x20];
    alignas(16) uint8_t objB[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        lab::putp(self, 4, (i & 1) ? (void*)objA : nullptr);
        lab::putp(self, 8, (i & 2) ? (void*)objB : nullptr);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fb390(self, k); });
    }
}

// Differential test: FUN_005ef150 (0x005EF150, __thiscall(this, a), RET 4): `r = this->vf21(a); return this->vf113(r)`.
// Slots 21 and 113 of the receiver's vtable are NAKED pass-through mocks (RET 4, like the real targets 0x005EF0E0 / 0x005EF120): each logs its slot, ECX, the EAX it is entered with and its
// stack argument, and returns its entry EAX unchanged / with only AL replaced / random. The original enters slot 21 with EAX = a and slot 113 with EAX = the first result, so a missing preload in
// the reimplementation shows in the log and in the full EAX compare. The vtable pointer is read once (the mock of slot 21 never changes it).
#include "lab.h"
#include "../../src/engine/FUN_005ef150.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(slot, self, eaxIn, a);
    return Leak(eaxIn);
}
__declspec(naked) void M21() { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       push 21
                                       call H
                                       add  esp, 16
                                       ret  4 } }
__declspec(naked) void M113() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 113
                                        call H
                                        add  esp, 16
                                        ret  4 } }
} // namespace

LAB_TEST(0x005EF150, 28, FUN_005ef150) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EF150;
    lab::MockVT vt;
    vt.set(21, (void*)&M21);
    vt.set(113, (void*)&M113);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ef150(self, nullptr, a); });
    }
}

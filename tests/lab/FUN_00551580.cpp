// Differential test: FUN_00551580 (0x00551580, __thiscall, no stack argument, plain RET) against the original code. Direct call mocked: 0x005444A0 (__thiscall, one stack argument,
// RET 4) at 0x005515A4, returning one of two slider objects. Their vtable slot 209 (+0x344, two stack arguments) is a NAKED mock that logs ECX, its entry EAX (= the object), both arguments, and
// returns the entry EAX unchanged / with only AL replaced / random (a reimplementation without the EAX preload fails the log). The mask this+0x9D is random, all-ones, zero, only bit 6, bits 0..5
// (EAX = 0x40 on the last iteration when bit 6 is clear). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00551580.cpp"

namespace {
uint32_t F1580_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl F1580_H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(0x344, self, a, b, eaxIn);
    return F1580_Partial(eaxIn);
}
__declspec(naked) void F1580_Slot() { __asm { push dword ptr [esp + 8]
                                             push dword ptr [esp + 8]
                                             push ecx
                                             push eax
                                             call F1580_H
                                             add  esp, 16
                                             ret  8 } }
} // namespace

LAB_TEST(0x00551580, 69, FUN_00551580) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00551580;
    lab::MockVT vt;
    vt.set(209, (void*)&F1580_Slot);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    lab::CallMocks cm;
    cm.mock(0x005444A0, (void*)&lab::MockPtr<0x005444A0, uint32_t>::fn);
    cm.sites({0x005515A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_retPtrs = {objA, objB};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        uint32_t mask;
        switch (c.rng.below(6)) {
            case 0: mask = 0; break;
            case 1: mask = 0xFFFFFFFFu; break;
            case 2: mask = 0x40; break;
            case 3: mask = 0x3F; break;
            case 4: mask = 0x40u | (c.rng.u32() & 0xFFFFFF00u); break;
            default: mask = c.rng.u32(); break;
        }
        lab::put32(self, 0x9D, mask);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00551580(self, nullptr); });
    }
}

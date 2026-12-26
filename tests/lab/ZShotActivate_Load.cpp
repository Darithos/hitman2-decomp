// Differential test: ZShotActivate::Load (0x004B7B40) against the original code. Slot 9 (call [vt+0x24], no stack argument) is a NAKED mock that sometimes returns WITHOUT writing EAX
// (the vtable pointer), sometimes only AL, sometimes all of EAX (entry EAX logged); its result is the argument of 0x004B7930 (mocked at its call site 0x004B7B54, __thiscall, RET 4,
// random full EAX). EAX = (r2 & 0xFFFFFF00) | 1; flag 0x40 of [this+8] must be cleared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZShotActivate_Load.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H9(uint32_t eaxIn, void* self) {
    lab::rec(9, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M9() { __asm { push ecx
                                      push eax
                                      call H9
                                      add  esp, 8
                                      ret } }
} // namespace

LAB_TEST(0x004B7B40, 31, ZShotActivate_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B7B40;
    lab::CallMocks cm;
    cm.mock(0x004B7930, (void*)&lab::MockU32<0x004B7930, uint32_t>::fn);
    cm.sites({0x004B7B54});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t lg[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lg, sizeof lg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lg, sizeof lg);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lg); }, [&] { return h2::impl::ZShotActivate_Load(self, nullptr, lg); });
    }
}

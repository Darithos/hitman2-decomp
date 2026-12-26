// Differential test: ZAnimSequence::StopSequence (0x004B2610) against the original code. 0x004B25B0 (__thiscall, no argument) is mocked at its call site 0x004B2613.
// Slot 23 (call [vt+0x5C], two stack arguments 0x10 and 0, RET 8) is a NAKED mock that, like real callees, sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes
// all of EAX; its entry EAX (the vtable pointer in the original) is logged too, so a missing preload shows up. EAX at the RET = the slot's result; byte +0x91 must be 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAnimSequence_StopSequence.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H23(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(23, self, a, b, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M23() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       push eax
                                       call H23
                                       add  esp, 16
                                       ret  8 } }
} // namespace

LAB_TEST(0x004B2610, 28, ZAnimSequence_StopSequence) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B2610;
    lab::CallMocks cm;
    cm.mock(0x004B25B0, (void*)&lab::MockU32<0x004B25B0>::fn);
    cm.sites({0x004B2613});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(23, (void*)&M23);
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) self[0x91] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAnimSequence_StopSequence(self, nullptr); });
    }
}

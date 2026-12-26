// Differential test: ZHM2MovementStand_Save (0x0052B0A0, thiscall RET 4) against the original code. The direct callee 0x00458470 (the ZMovementStand::Save part: __thiscall, one stack argument, real RET 4) is mocked.
// The ZAnimDefsList member at +0x2F0 is called through its vtable slot 2 (call [vt+8], one stack argument, the callee pops 4): the slot is a NAKED mock that, like a real callee,
// sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX, and that logs its ENTRY EAX (the vtable pointer): the final EAX = (result & 0xFFFFFF00) | 1 is
// compared in full, and a missing preload shows in the log.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHM2MovementStand_Save.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                                         // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }      // only AL written
        default: return lab::ret32();                                                                 // all of EAX
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void MSlot() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 2
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x0052B0A0, 37, ZHM2MovementStand_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0052B0A0;
    lab::CallMocks cm;
    cm.mock(0x00458470, (void*)&lab::MockU32<0x00458470, uint32_t>::fn);   // __thiscall, one stack argument (the stream)
    cm.sites({0x0052B0A9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(2, (void*)&MSlot);
    alignas(16) uint8_t self[0x600];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x2F0, vt.slot);
        void* const stream = (void*)(uintptr_t)c.rng.u32();                    // only passed on (every callee is mocked)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2MovementStand_Save(self, nullptr, stream); });
    }
}

// Differential test: ZMovementBaseMove::Load (0x004587E0, thiscall RET 4) against the original code. Direct callee 0x00458160 (the ZMovementBase part: __thiscall, RET 4) is mocked.
// The three sub-objects at +0x20, +0x94, +0x108 are called through their vtable slot 3 (call [vt+0xC], one stack argument, the callee pops 4): the slot is a NAKED mock that, like a real
// callee, sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX, and that logs its ENTRY EAX (the vtable pointer at calls 1 and 3, the previous
// result at call 2): the final EAX = (result of the third call & 0xFFFFFF00) | 1 is compared in full, and a missing preload shows in the log.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMovementBaseMove_Load.cpp"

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
        push 3
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004587E0, 63, ZMovementBaseMove_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004587E0;
    lab::CallMocks cm;
    cm.mock(0x00458160, (void*)&lab::MockU32<0x00458160, uint32_t>::fn);   // __thiscall, one stack argument (the stream)
    cm.sites({0x004587E9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&MSlot);
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x20, vt.slot);
        lab::putp(self, 0x94, vt.slot);
        lab::putp(self, 0x108, vt.slot);
        void* const stream = (void*)(uintptr_t)c.rng.u32();                    // only passed on (every callee is mocked)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMovementBaseMove_Load(self, nullptr, stream); });
    }
}

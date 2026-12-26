// Differential test: ZEventRelay_RelayMessage (0x004D4E80) against the original code. One virtual call through the object at +0x6E: slot 71 (3 stack arguments, RET 0xC). The slot is a NAKED
// mock that, like real callees, sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX; the entry EAX (the original's `mov eax,[this+0x78]`) is logged, so a
// missing preload in the reimplementation shows up in the call log and in the returned EAX (compared in full).
#include "lab.h"
#include "../../src/engine/ZEventRelay_RelayMessage.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }   // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H71(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(slot, self, a, b, c, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M71() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        push 71
        call H71
        add  esp, 24
        ret  12
    }
}
} // namespace

LAB_TEST(0x004D4E80, 34, ZEventRelay_RelayMessage) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D4E80;
    lab::MockVT vt;
    vt.set(71, (void*)&M71);
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t target[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(target, sizeof target);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(target, 0, vt.slot);
        lab::putp(self, 0x6E, target);
        const uint32_t msg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg); }, [&] { return h2::impl::ZEventRelay_RelayMessage(self, nullptr, msg); });
    }
}

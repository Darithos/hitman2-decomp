// Differential test: FUN_005eb1b0 (0x005EB1B0) against the original code (__thiscall, one argument, RET 4): a1.vf2(0x14); FUN_005ee080(this, a1); mov al,1.
//  * a1 is a mock object with a vtable: slot 2 (`call [vt+8]`, ECX = a1, one stack argument 0x14, RET 4) is a NAKED EAX pass-through mock (logs ECX, the argument, the entry EAX = a1's vtable pointer;
//    returns the entry EAX unchanged / with only AL replaced / random).
//  * 0x005EE080 (direct call at 0x005EB1C4, __thiscall, one stack argument, RET 4 read from its asm) is a NAKED EAX pass-through mock too: it logs ECX, a1 and its entry EAX (= the vf2 result in the
//    original) and returns the entry EAX unchanged / only AL replaced / random.
// The full EAX ((callee EAX & 0xFFFFFF00) | 1) is compared, so a missing preload fails on the call log and on bits 8..31.
// LIMIT: the receiver class of a1.vf2 is unknown (a1 is a stream-like object passed by the caller), so the slot-2 arity (1 argument, RET 4) is taken from the push count; 0x005EE080 makes the same call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005eb1b0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H2(void* self, uint32_t eaxIn, uint32_t a) { lab::rec(2, self, a, eaxIn); return Leak(eaxIn); }
__declspec(naked) void MVf2() {                                 // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H2
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HEE(void* self, uint32_t eaxIn, uint32_t a) { lab::rec(0x005EE080, self, a, eaxIn); return Leak(eaxIn); }
__declspec(naked) void M5EE080() {                              // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HEE
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005EB1B0, 32, FUN_005eb1b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005EB1B0;
    lab::MockVT vt;
    vt.set(2, (void*)&MVf2);
    lab::CallMocks cm;
    cm.mock(0x005EE080, (void*)&M5EE080);
    cm.sites({0x005EB1C4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], a1[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::putp(a1, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005eb1b0(self, nullptr, a1); });
    }
}

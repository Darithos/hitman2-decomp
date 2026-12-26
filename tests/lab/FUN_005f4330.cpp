// Differential test: FUN_005f4330 (0x005F4330) against the original code: `r = 0x005F9810(this, a1) ; o = [this+0x20] ; if (o) r = o.vf8(a1)`; EAX = r.
//  * 0x005F9810 (__thiscall, RET 4, writes [this+0xC] = a1 and returns a1 in all of EAX) is mocked at its site 0x005F4339: it logs ECX and a1 and returns a random FULL EAX (it writes all of EAX);
//  * slot 8 (call [vt+0x20], one stack argument it pops) of the receiver is a NAKED RET 4 mock that logs ECX, its entry EAX (= the vtable pointer; a missing preload shows in the log) and the
//    argument, and returns its entry EAX unchanged / with only AL replaced / random (the real target 0x005FC070 jumps on to slot 6, RET 4);
//  * the receiver is null a third of the time (then EAX is the 0x005F9810 mock's result).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f4330.cpp"

namespace {
uint32_t __cdecl H8(void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(8, ecxv, eaxIn, a1);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M8() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H8
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005F4330, 32, FUN_005f4330) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F4330;
    lab::CallMocks cm;
    cm.mock(0x005F9810, (void*)&lab::MockU32<0x005F9810, uint32_t>::fn);
    cm.sites({0x005F4339});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(8, (void*)&M8);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recv[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recv, sizeof recv);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recv, sizeof recv);
        lab::putp(recv, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x20, 0);
        else lab::putp(self, 0x20, recv);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f4330(self, nullptr, a1); });
    }
}

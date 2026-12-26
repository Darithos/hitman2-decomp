// Differential test: FUN_005198a0 (0x005198A0) against the original code. Two virtual calls through `this` (slot 309 = +0x4D4, slot 308 = +0x4D0, no stack argument, RET 0) and two direct
// calls (0x005177D0 and 0x005178F0: __thiscall, ONE stack argument 0, RET 4). All four are NAKED mocks that log their entry EAX, the receiver and the argument, and sometimes return their entry
// EAX unchanged, sometimes write only AL, sometimes a full EAX: the EAX chain (vtable pointer -> r1 -> r2 -> r3) and the final EAX (= the last call's) are compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005198a0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return lab::ret32() & 0xFFu;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, uint32_t eaxIn, void* self) {
    lab::rec(id, self, eaxIn);
    return PartialEax(eaxIn);
}
uint32_t __cdecl H1(uint32_t id, uint32_t eaxIn, void* self, uint32_t a0) {
    lab::rec(id, self, a0, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M309() { __asm { push ecx
                                        push eax
                                        push 309
                                        call H0
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M308() { __asm { push ecx
                                        push eax
                                        push 308
                                        call H0
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M5177D0() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            push 0x005177D0
                                            call H1
                                            add  esp, 16
                                            ret  4 } }
__declspec(naked) void M5178F0() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            push 0x005178F0
                                            call H1
                                            add  esp, 16
                                            ret  4 } }
} // namespace

LAB_TEST(0x005198A0, 41, FUN_005198a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005198A0;
    lab::MockVT vt;
    vt.set(309, (void*)&M309);
    vt.set(308, (void*)&M308);
    lab::CallMocks cm;
    cm.mock(0x005177D0, (void*)&M5177D0);
    cm.mock(0x005178F0, (void*)&M5178F0);
    cm.sites({0x005198B9, 0x005198C2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005198a0(self, nullptr); });
    }
}

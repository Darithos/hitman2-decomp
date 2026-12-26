// Differential test: ZHITMAN2_PickLockEnd (0x0051C140, __thiscall, no stack argument, plain RET, ends in a TAIL JUMP to 0x005207E0) against the original code.
// The hitman's mock vtable: slot 310 (`call [eax+0x4D8]`, no stack argument), slot 239 (`call [edx+0x3BC]`, one stack argument 0xB, RET 4) and slot 271 (`call [eax+0x43C]`, two stack arguments 0xB, 0;
// RET 8) are NAKED EAX pass-throughs that log ECX, the arguments and the ENTRY EAX and return 0 / the entry EAX / only AL replaced / random EAX. The tail target 0x005207E0 (the `jmp` site 0x0051C181 is
// mocked like a call; plain RET, ECX = this) is a naked pass-through too: the function's EAX is whatever the target leaves (entry EAX with partial writes), compared in full. The stores (dword +0x113A, byte
// +0x1134) are the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_PickLockEnd.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;                                           // AL = 0
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) { lab::rec(id, self, eaxIn); return Leak(eaxIn); }
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1) { lab::rec(id, self, a1, eaxIn); return Leak(eaxIn); }
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) { lab::rec(id, self, a1, a2, eaxIn); return Leak(eaxIn); }
__declspec(naked) void M310() { __asm { push eax
                                        push ecx
                                        push 310
                                        call H0
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M239() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 239
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void M271() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push eax
                                        push ecx
                                        push 271
                                        call H2
                                        add  esp, 20
                                        ret  8 } }
__declspec(naked) void M5207E0() { __asm { push eax
                                           push ecx
                                           push 0x5207E0
                                           call H0
                                           add  esp, 12
                                           ret } }
} // namespace

LAB_TEST(0x0051C140, 70, ZHITMAN2_PickLockEnd) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051C140;
    lab::MockVT vt;
    vt.set(310, (void*)&M310);
    vt.set(239, (void*)&M239);
    vt.set(271, (void*)&M271);
    lab::CallMocks cm;
    cm.mock(0x005207E0, (void*)&M5207E0);
    cm.sites({0x0051C181});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_PickLockEnd(self, nullptr); });
    }
}

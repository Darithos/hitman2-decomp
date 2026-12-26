// Differential test: ZHITMAN2_ControlCloseCombat (0x0051D830, __thiscall, no stack argument, plain RET, ends in a TAIL JUMP to 0x0051BC10) against the original code.
// The hitman's mock vtable: slot 309 (`call [eax+0x4D4]`, no stack argument) and slot 239 (`call [edx+0x3BC]`, one stack argument -1, RET 4) are NAKED EAX pass-throughs that log ECX, the argument and the
// ENTRY EAX and return 0 / the entry EAX / only AL replaced / random EAX. The tail target 0x0051BC10 (the `jmp` site 0x0051D872 is mocked like a call; plain RET, ECX = this) is a naked pass-through too.
// The tested fields (dword +0x440 bit 0x10000, bytes +0x1170 and +0x1174) are driven to zero / non-zero explicitly. The full EAX is compared (the early-out paths leave EAX = 0, the byte, or a callee result).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_ControlCloseCombat.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;                                           // AL = 0, upper bytes random
        default: return lab::ret32() & 0xFFu ? 0u : lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) { lab::rec(id, self, eaxIn); return Leak(eaxIn); }
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1) { lab::rec(id, self, a1, eaxIn); return Leak(eaxIn); }
__declspec(naked) void M309() { __asm { push eax
                                        push ecx
                                        push 309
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
__declspec(naked) void M51BC10() { __asm { push eax
                                           push ecx
                                           push 0x51BC10
                                           call H0
                                           add  esp, 12
                                           ret } }
} // namespace

LAB_TEST(0x0051D830, 73, ZHITMAN2_ControlCloseCombat) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051D830;
    lab::MockVT vt;
    vt.set(309, (void*)&M309);
    vt.set(239, (void*)&M239);
    lab::CallMocks cm;
    cm.mock(0x0051BC10, (void*)&M51BC10);
    cm.sites({0x0051D872});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t f = lab::get32(self, 0x440);
        lab::put32(self, 0x440, c.rng.below(3) == 0 ? (f | 0x10000u) : (f & ~0x10000u));
        if (c.rng.below(5) == 0) self[0x1170] = 0;
        else if (self[0x1170] == 0) self[0x1170] = 1;
        if (c.rng.below(3) != 0) self[0x1174] = 0;
        else if (self[0x1174] == 0) self[0x1174] = 7;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_ControlCloseCombat(self, nullptr); });
    }
}

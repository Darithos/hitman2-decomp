// Differential test: FUN_00571be0 (0x00571BE0) against the original code (__thiscall, one unused stack arg, RET 4).
// this->0x1C points at the object `o` (vtable vtO). Its slot 311 is a NAKED mock (no argument) that logs ECX and the entry EAX and returns: 0 / its entry EAX
// unchanged (the vtable pointer: vtO's dword 0 is made to point at vtS, so that pointer is itself a valid receiver for slot 115) / the object `s` (vtable vtS).
// Slot 115 of vtS: NAKED, one stack arg, RET 4, logs ECX, the arg, the entry EAX (s in the original) and the entry EDX (vtS); returns the entry EAX unchanged
// (low byte zero or not) / only AL written (zero a third of the time) / random. 0x00503FC0 (site 0x00571C07): MockU32, no argument (RET; logs ECX).
// Size 48 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x00571C0D (3 bytes); 0x00571C10 starts the next function.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00571be0.cpp"

namespace {
alignas(16) uint8_t t571be0_s[0x20];
uint32_t __cdecl t571be0_H311(void* self, uint32_t eaxIn) {
    lab::rec(311, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return 0u;
        case 1: return eaxIn;
        default: return (uint32_t)(uintptr_t)t571be0_s;
    }
}
__declspec(naked) void t571be0_M311() {
    __asm {
        push eax
        push ecx
        call t571be0_H311
        add  esp, 8
        ret
    }
}
uint32_t __cdecl t571be0_H115(const uint32_t* a, uint32_t edxIn, uint32_t eaxIn, void* self) {
    lab::rec(115, self, a[0], eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((lab::ret32() % 3 == 0) ? 0u : (lab::ret32() & 0xFFu));
        default: return lab::ret32();
    }
}
__declspec(naked) void t571be0_M115() {
    __asm {
        push ecx
        push eax
        push edx
        lea  eax, [esp + 16]
        push eax
        call t571be0_H115
        add  esp, 16
        ret  4
    }
}
}

LAB_TEST(0x00571BE0, 48, FUN_00571be0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00571BE0;
    lab::CallMocks cm;
    cm.mock(0x00503FC0, (void*)&lab::MockU32<0x00503FC0>::fn);
    cm.sites({0x00571C07});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtO, vtS;
    vtO.set(311, (void*)&t571be0_M311);
    vtS.set(115, (void*)&t571be0_M115);
    vtO.set(0, (void*)vtS.slot);                     // vtO used as an object (slot 311 returned its entry EAX): its "vtable" is vtS
    alignas(16) uint8_t self[0x20], o[0x20];
    uint8_t* const s = t571be0_s;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sc.add(s, sizeof t571be0_s);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, s, sizeof t571be0_s);
        lab::putp(self, 0x1C, o);
        lab::putp(o, 0, vtO.slot);
        lab::putp(s, 0, vtS.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00571be0(self, nullptr, a); });
    }
}

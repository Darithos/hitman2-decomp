// Differential test: FUN_00496d90 (0x00496D90, __thiscall, RET 8) against the original code. No globals. Direct calls mocked: 0x005B2B40 (text length, __thiscall no stack arg, zero about half
// of the time), 0x005B3060 (text pointer, __thiscall no stack arg), 0x005BC210 (NAKED pass-through, ECX = object, 1 stack arg, RET 4). Virtual slots 36 (3 stack args) and 37 (2 stack args)
// of this are NAKED pass-throughs too (entry EAX returned sometimes / only AL replaced / random / zero); each logs its entry EAX, so a missing preload fails. EAX = 0 or the 0x005BC210
// result compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00496d90.cpp"

namespace {
uint32_t __cdecl f96_H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(slot, self, a, b, c, eaxIn);
    const uint32_t x = lab::ret32();
    switch (x % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void f96_M36() { __asm { push dword ptr [esp + 12]
                                          push dword ptr [esp + 12]
                                          push dword ptr [esp + 12]
                                          push ecx
                                          push eax
                                          push 36
                                          call f96_H
                                          add  esp, 24
                                          ret  12 } }
__declspec(naked) void f96_M37() { __asm { push 0
                                          push dword ptr [esp + 12]
                                          push dword ptr [esp + 12]
                                          push ecx
                                          push eax
                                          push 37
                                          call f96_H
                                          add  esp, 24
                                          ret  8 } }
__declspec(naked) void f96_M5BC210() { __asm { push 0
                                              push 0
                                              push dword ptr [esp + 12]
                                              push ecx
                                              push eax
                                              push 0x005BC210
                                              call f96_H
                                              add  esp, 24
                                              ret  4 } }
} // namespace

LAB_TEST(0x00496D90, 93, FUN_00496d90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00496D90;
    lab::MockVT vt;
    vt.set(36, (void*)&f96_M36);
    vt.set(37, (void*)&f96_M37);
    lab::CallMocks cm;
    cm.mock(0x005B2B40, (void*)&lab::MockZ<0x005B2B40>::fn);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x005BC210, (void*)&f96_M5BC210);
    cm.sites({0x00496DB0, 0x00496DBE, 0x00496DE3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x7A, 0);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00496d90(self, nullptr, a1, a2); });
    }
}

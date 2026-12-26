// Differential test: FUN_005cb160 (0x005CB160) against the original code. __thiscall, one stack argument (a chunk record), RET 4. The record's range is inline (flags 0) or at an offset stored at rec+8 (flags
// 0x40/0x80/0xC0); this+4 / this+8 receive the two range dwords; 0x005CB1C0 (__thiscall, two stack arguments, RET 8) is mocked TWICE-called as a NAKED EAX pass-through that logs ECX, its entry EAX and both
// arguments and returns the entry EAX unchanged / with only AL replaced / random (so the preload of EAX before each call is observable). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005cb160.cpp"

namespace {
uint32_t __cdecl t05cb160_H(uint32_t eaxIn, void* ecxIn, uint32_t a1, uint32_t a2) {
    lab::rec(0x005CB1C0, ecxIn, eaxIn, a1, a2);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t05cb160_M() {
    __asm {
        push ecx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call t05cb160_H
        add  esp, 16
        pop  ecx
        ret  8
    }
}
}

LAB_TEST(0x005CB160, 89, FUN_005cb160) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CB160;
    lab::CallMocks cm;
    cm.mock(0x005CB1C0, (void*)&t05cb160_M);
    cm.sites({0x005CB1A2, 0x005CB1AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        const uint32_t flags = c.rng.below(4) << 30;
        lab::put32(rec, 4, flags | (c.rng.u32() & 0x3FFFFFFFu));
        if (flags != 0) lab::put32(rec, 8, 0x20 + 4 * c.rng.below(0x30));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rec); }, [&] { return h2::impl::FUN_005cb160(self, nullptr, rec); });
    }
}

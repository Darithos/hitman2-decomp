// Differential test: FUN_004086a0 (0x004086A0, RET 4, __thiscall) against the original. `node` has a flag byte at +8; a linked list starts at [node+4] (element: data pointer at +0, next at +5);
// each data block holds a dword at +0 (0 or not) and the action pointer at +4; actions have the flag byte at +0x42 (bit 0x10 drives the call of 0x00409510), +0x41 and a dword at +0x15.
// 0x00409510 is __stdcall (RET 4, reads [esp+4], never reads ECX) and is mocked by a NAKED pass-through (its entry EAX = the data pointer comes back unchanged / with only AL replaced / random); the mock
// also rewrites the action's flag byte +0x42 (the original re-reads it after the call). EAX = node on the early exits, else the EAX the last element leaves (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004086a0.cpp"

namespace {
uint32_t __cdecl F86A0_MH(uint32_t eaxIn, uint8_t* a) {
    lab::rec(0x00409510, nullptr, a, eaxIn);
    a[0x42] = (uint8_t)lab::ret32();
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void F86A0_M9510() { __asm { push dword ptr [esp + 4]
                                               push eax
                                               call F86A0_MH
                                               add  esp, 8
                                               ret  4 } }
}

LAB_TEST(0x004086A0, 83, FUN_004086a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004086A0;
    lab::CallMocks cm;
    cm.mock(0x00409510, (void*)&F86A0_M9510);
    cm.sites({0x004086D2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t node[0x20];
    alignas(16) uint8_t el[3][0x10];
    alignas(16) uint8_t dd[3][0x10];
    alignas(16) uint8_t act[3][0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    for (int k = 0; k < 3; ++k) { sc.add(el[k], sizeof el[k]); sc.add(dd[k], sizeof dd[k]); sc.add(act[k], sizeof act[k]); }
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        const int len = (int)c.rng.below(4);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, el[k], sizeof el[k]);
            lab::fill(c.rng, dd[k], sizeof dd[k]);
            lab::fill(c.rng, act[k], sizeof act[k]);
            lab::putp(el[k], 0, dd[k]);
            lab::putp(el[k], 5, k + 1 < len ? (void*)el[k + 1] : nullptr);
            lab::put32(dd[k], 0, c.rng.below(3) == 0 ? c.rng.u32() | 1u : 0u);
            lab::putp(dd[k], 4, act[k]);
        }
        lab::putp(node, 4, len > 0 ? (void*)el[0] : nullptr);
        node[8] = c.rng.below(4) == 0 ? 0 : (uint8_t)(c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_004086a0(self, nullptr, node); });
    }
}

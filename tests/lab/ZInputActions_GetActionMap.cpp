// Differential test: ZInputActions_GetActionMap (0x00409000, RET 4, __thiscall) against the original. The iterator object (this+0x121C) has a mock vtable: slot 18 (one stack argument = the 12-byte
// iterator buffer on the callee's stack, WRITTEN by the mock; its address is never logged) and slot 20 (a NAKED pass-through: it logs the 12 buffer bytes and its entry EAX (= the vtable pointer),
// rewrites the buffer (first dword 0 about a third of the time: the loop ends) and returns an element block, the entry EAX itself or the entry EAX with only AL replaced; the mock vtable is
// 256-aligned and 2 KB so those stay valid pointers for the original's unchecked `[eax+0x19]`). `key` equals the +0x19 dword of a random element about half of the time. EAX compared in full.
#include "lab.h"
#include "../../src/engine/ZInputActions_GetActionMap.cpp"

namespace {
alignas(256) lab::MockVT g_zagmVt;
alignas(16) uint8_t g_zagmEl[3][0x40];
uint32_t __cdecl ZAGM_H20(uint32_t eaxIn, void* ecxIn, uint8_t* buf) {
    lab::rec(20, ecxIn, eaxIn);
    for (int i = 0; i < 12; ++i) lab::g_env.log.push_back(buf[i]);
    for (int i = 0; i < 12; ++i) buf[i] = (uint8_t)lab::ret32();
    if (lab::ret32() % 3 == 0) memset(buf, 0, 4);
    else buf[0] |= 1;
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return (uint32_t)(uintptr_t)g_zagmEl[lab::ret32() % 3];
    }
}
__declspec(naked) void ZAGM_M20() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call ZAGM_H20
                                            add  esp, 12
                                            ret  4 } }
void __fastcall ZAGM_M18(void* self, void*, uint8_t* buf) {
    lab::rec(18, self);
    for (int i = 0; i < 12; ++i) buf[i] = (uint8_t)lab::ret32();
    if (lab::ret32() % 4 == 0) memset(buf, 0, 4); else buf[0] |= 1;
}
}

LAB_TEST(0x00409000, 94, ZInputActions_GetActionMap) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00409000;
    g_zagmVt.set(18, (void*)&ZAGM_M18);
    g_zagmVt.set(20, (void*)&ZAGM_M20);
    alignas(16) uint8_t self[0x1240];
    alignas(16) uint8_t it[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(it, sizeof it);
    for (int k = 0; k < 3; ++k) sc.add(g_zagmEl[k], sizeof g_zagmEl[k]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, it, sizeof it);
        lab::putp(it, 0, g_zagmVt.slot);
        for (int k = 0; k < 3; ++k) lab::fill(c.rng, g_zagmEl[k], sizeof g_zagmEl[k]);
        lab::putp(self, 0x121C, c.rng.below(5) == 0 ? nullptr : (void*)it);
        const uint32_t key = c.rng.coin() ? lab::get32(g_zagmEl[c.rng.below(3)], 0x19) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::ZInputActions_GetActionMap(self, nullptr, key); });
    }
}

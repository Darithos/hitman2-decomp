// Differential test: ZMovementStand_GetAnims (0x00458520) against the original code. 8 x vf22(name) + 6 x vf21(field) on `this`, 7 x vf0(a, i, w) on three embedded lists.
// Every mock is NAKED: it logs ECX, its stack args and its ENTRY EAX, and sometimes returns without writing EAX / writes only AL / writes all of EAX, so a missing EAX preload
// shows up in the call log, in the stored fields and in the final EAX (compared in full).
#include "lab.h"
#include "../../src/engine/ZMovementStand_GetAnims.cpp"

namespace {
uint32_t ZMSGA_T_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl ZMSGA_T_H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return ZMSGA_T_Partial(eaxIn);
}
uint32_t __cdecl ZMSGA_T_H3(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t w) {
    lab::rec(0x1000u, self, a, b, w, eaxIn);
    return ZMSGA_T_Partial(eaxIn);
}
__declspec(naked) void ZMSGA_T_M22() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               push 22
                                               call ZMSGA_T_H1
                                               add  esp, 16
                                               ret  4 } }
__declspec(naked) void ZMSGA_T_M21() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               push 21
                                               call ZMSGA_T_H1
                                               add  esp, 16
                                               ret  4 } }
__declspec(naked) void ZMSGA_T_M0() { __asm { push dword ptr [esp + 12]
                                              push dword ptr [esp + 12]
                                              push dword ptr [esp + 12]
                                              push ecx
                                              push eax
                                              call ZMSGA_T_H3
                                              add  esp, 20
                                              ret  12 } }
} // namespace

LAB_TEST(0x00458520, 346, ZMovementStand_GetAnims) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00458520;
    lab::MockVT vt;
    vt.set(22, (void*)&ZMSGA_T_M22);
    vt.set(21, (void*)&ZMSGA_T_M21);
    lab::MockVT vl;
    vl.set(0, (void*)&ZMSGA_T_M0);
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0xdc, vl.slot);
        lab::putp(self, 0x154, vl.slot);
        lab::putp(self, 0x1cc, vl.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMovementStand_GetAnims(self, nullptr); });
    }
}

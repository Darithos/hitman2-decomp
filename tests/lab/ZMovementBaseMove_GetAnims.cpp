// Differential test: ZMovementBaseMove_GetAnims (0x00458F70) against the original code. 29 x vf22(name) + 29 x vf21(record) on `this`, 12 x vf0(anim, index, weight) on
// the three embedded lists (+0x20, +0x94, +0x108), two conditional 6-dword copies.
// Every mock is NAKED: it logs ECX, its stack args and its ENTRY EAX, and sometimes returns without writing EAX / writes only AL / writes all of EAX, so a missing EAX preload
// shows up in the call log, in the stored fields and in the final EAX (compared in full). Pop counts = the real targets' RET n (vf22 / vf21: 1 through the owner forwarders,
// vf0 = ZAnimDefsList::Add 0x00457900 RET 0xC).
// The vf21 mock writes into the record it receives (dword 0 = 0 in about 1 case of 3, the other five dwords random), so the `== 0` tests after the calls take both ways and the
// copied bytes depend on what the calls wrote (the post-state of `self` shows a wrong source, length or order).
#include "lab.h"
#include "../../src/engine/ZMovementBaseMove_GetAnims.cpp"

namespace {
uint32_t ZMBMGA_T_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl ZMBMGA_T_H22(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(22, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    if (r % 4 == 0) return 0u;   // a missing anim: 0 (drives the `== 0` copies)
    return ZMBMGA_T_Partial(eaxIn);
}
uint32_t __cdecl ZMBMGA_T_H21(uint32_t eaxIn, void* self, uint8_t* rec) {
    lab::rec(21, self, rec, eaxIn);
    const uint32_t m = lab::ret32();
    if (m % 2 == 0) {
        lab::put32(rec, 0, (m % 6 == 0) ? 0u : lab::ret32());
        for (int k = 1; k < 6; ++k) lab::put32(rec, 4 * k, lab::ret32());
    }
    return ZMBMGA_T_Partial(eaxIn);
}
uint32_t __cdecl ZMBMGA_T_H0(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t w) {
    lab::rec(0x1000u, self, a, b, w, eaxIn);
    return ZMBMGA_T_Partial(eaxIn);
}
__declspec(naked) void ZMBMGA_T_M22() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                call ZMBMGA_T_H22
                                                add  esp, 12
                                                ret  4 } }
__declspec(naked) void ZMBMGA_T_M21() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                call ZMBMGA_T_H21
                                                add  esp, 12
                                                ret  4 } }
__declspec(naked) void ZMBMGA_T_M0() { __asm { push dword ptr [esp + 12]
                                               push dword ptr [esp + 12]
                                               push dword ptr [esp + 12]
                                               push ecx
                                               push eax
                                               call ZMBMGA_T_H0
                                               add  esp, 20
                                               ret  12 } }
} // namespace

LAB_TEST(0x00458F70, 1292, ZMovementBaseMove_GetAnims) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00458F70;
    lab::MockVT vt;
    vt.set(22, (void*)&ZMBMGA_T_M22);
    vt.set(21, (void*)&ZMBMGA_T_M21);
    lab::MockVT vl;
    vl.set(0, (void*)&ZMBMGA_T_M0);
    alignas(16) uint8_t self[0x460];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x20, vl.slot);
        lab::putp(self, 0x94, vl.slot);
        lab::putp(self, 0x108, vl.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMovementBaseMove_GetAnims(self, nullptr); });
    }
}

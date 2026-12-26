// Differential test: FUN_005b3ea0 (0x005B3EA0, __thiscall, two stack arguments, RET 8). h = this.vf3(a1) (call [vt+0xC], EAX at the call = the vtable pointer); h == 0 -> 0; obj = [h]; obj null ->
// AL = 1; else obj.vf18(&it) (call [vt+0x48], writes the 12-byte frame slot), e = obj.vf20(&it) (call [vt+0x50]) and, while it[0] != 0, e.vf4(a2) (call [vt+0x10]) then the next vf20. EAX =
// (last EAX & 0xFFFFFF00) | 1 (the last slot-20 result / h). Slot 3 and slot 20 mocks are NAKED PASS-THROUGHS (entry EAX = a vtable pointer, which is also a valid object because the vtable's
// dword 0 points at itself), partial or random results are returned only when the iteration ends (no dereference). The mocks log the CONTENTS of the iterator slot, never the stack address.
// The alignment filler lea ecx,[ecx] at 0x005B3EDD (3 bytes, executed by the original) is skipped by ours (reported).
#include "lab.h"
#include "../../src/engine/FUN_005b3ea0.cpp"

namespace {
alignas(16) uint8_t sti_3ea0_elem[3][0x20];
alignas(16) uint8_t sti_3ea0_hold[3][0x20];
uint32_t __cdecl sti_3ea0_H3(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(3, ecxIn, a);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return 0;
        default: return (uint32_t)(uintptr_t)sti_3ea0_hold[lab::ret32() % 3];
    }
}
__declspec(naked) void sti_3ea0_M3() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call sti_3ea0_H3
                                               add  esp, 12
                                               ret  4 } }
uint32_t __fastcall sti_3ea0_M18(void* self, void*, uint32_t* out) {
    lab::rec(18, self);
    out[0] = lab::ret32(); out[1] = lab::ret32(); out[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall sti_3ea0_M4(void* self, void*, uint32_t a) { lab::rec(4, self, a); return lab::ret32(); }
uint32_t __cdecl sti_3ea0_H20(uint32_t eaxIn, void* ecxIn, uint32_t* out) {
    lab::rec(20, ecxIn, out[0], out[1], out[2]);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) {
        out[0] = 0;
        switch ((r >> 4) % 3) {
            case 0: return eaxIn;
            case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
            default: return lab::ret32();
        }
    }
    out[0] = lab::ret32() | 1u;
    return (lab::ret32() & 1) ? eaxIn : (uint32_t)(uintptr_t)sti_3ea0_elem[lab::ret32() % 3];
}
__declspec(naked) void sti_3ea0_M20() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                call sti_3ea0_H20
                                                add  esp, 12
                                                ret  4 } }
} // namespace

LAB_TEST(0x005B3EA0, 111, FUN_005b3ea0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B3EA0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t objBlk[0x20];
    lab::MockVT vt;
    vt.set(0, vt.slot);                                  // the vtable's dword 0 = the vtable: a passed-through vtable pointer is a usable object
    vt.set(3, (void*)&sti_3ea0_M3);
    vt.set(18, (void*)&sti_3ea0_M18);
    vt.set(20, (void*)&sti_3ea0_M20);
    vt.set(4, (void*)&sti_3ea0_M4);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objBlk, sizeof objBlk);
    for (auto& e : sti_3ea0_elem) sc.add(e, sizeof e);
    for (auto& h : sti_3ea0_hold) sc.add(h, sizeof h);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objBlk, sizeof objBlk);
        lab::putp(self, 0, vt.slot);
        lab::putp(objBlk, 0, vt.slot);
        for (auto& e : sti_3ea0_elem) { lab::fill(c.rng, e, sizeof e); lab::putp(e, 0, vt.slot); }
        for (auto& h : sti_3ea0_hold) {
            lab::fill(c.rng, h, sizeof h);
            const uint32_t k = c.rng.below(4);
            lab::putp(h, 0, k == 0 ? nullptr : (k == 1 ? (void*)vt.slot : (void*)objBlk));
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, a1, a2); },
                  [&] { return h2::impl::FUN_005b3ea0(self, nullptr, a1, a2); });
    }
}

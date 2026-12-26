// Differential test: FUN_00579770 (0x00579770, RET 0x10, ECX never read) against the original code: `obj->vf6(a3, a1, a2)` through the object passed as the 4th argument (slot 0x18/4 = 6 of its
// own vtable, three stack arguments, ECX = obj, EDX = the last pushed value = a3, EAX = the vtable pointer). Slot 6 is a NAKED EAX pass-through mock (`ret 12`) that logs ECX, EDX, the entry EAX
// and the three stack arguments and returns the entry EAX unchanged / partial / random: the full EAX, the argument ORDER (a3, a1, a2) and the registers at the call are compared. The original
// is called __stdcall (ECX random: it is never read).
#include "lab.h"
#include "../../src/engine/FUN_00579770.cpp"

namespace {
uint32_t __cdecl F9770_H(uint32_t eaxIn, uint32_t ecxv, uint32_t edxv, uint32_t p1, uint32_t p2, uint32_t p3) {
    lab::rec(6, (void*)ecxv, edxv, p1, p2, p3);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void F9770_Slot6() {          // __thiscall, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push edx
        push ecx
        push eax
        call F9770_H
        add  esp, 24
        ret  12
    }
}
// ECX / EDX random, four stack arguments pushed right to left, the callee pops 16 bytes.
__declspec(noinline) uint32_t F9770_DriveOrig(uint32_t ecxv, uint32_t edxv, uint32_t a1, uint32_t a2, uint32_t a3, void* obj) {
    uint32_t r;
    __asm {
        push obj
        push a3
        push a2
        push a1
        mov  ecx, ecxv
        mov  edx, edxv
        mov  eax, 0x00579770
        call eax
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x00579770, 27, FUN_00579770) {
    lab::MockVT vt;
    vt.set(6, (void*)&F9770_Slot6);
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::putp(obj[0], 0, vt.slot);
        lab::putp(obj[1], 0, vt.slot);
        void* const o = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t ecxv = c.rng.u32(), edxv = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return F9770_DriveOrig(ecxv, edxv, a1, a2, a3, o); },
                  [&] { return h2::impl::FUN_00579770((void*)(uintptr_t)ecxv, (void*)(uintptr_t)edxv, a1, a2, a3, o); });
    }
}

// Differential test: FUN_00579790 (0x00579790, RET 0xC, ECX never read) against the original code: `obj->vf6(a2)` through the object passed as the FIRST argument (slot 0x18/4 = 6 of its own
// vtable, one stack argument, ECX = obj, EDX = a2, EAX = the vtable pointer); the third argument is never read. Slot 6 is a NAKED EAX pass-through mock (`ret 4`) that logs ECX, EDX, the
// entry EAX and the stack argument and returns the entry EAX unchanged / partial / random: the full EAX, the argument and the registers at the call are compared. The original is called
// __stdcall (ECX random: it is never read).
#include "lab.h"
#include "../../src/engine/FUN_00579790.cpp"

namespace {
uint32_t __cdecl F9790_H(uint32_t eaxIn, uint32_t ecxv, uint32_t edxv, uint32_t p1) {
    lab::rec(6, (void*)ecxv, edxv, p1);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void F9790_Slot6() {          // __thiscall, RET 4
    __asm {
        push dword ptr [esp + 4]
        push edx
        push ecx
        push eax
        call F9790_H
        add  esp, 16
        ret  4
    }
}
// ECX / EDX random, three stack arguments pushed right to left, the callee pops 12 bytes.
__declspec(noinline) uint32_t F9790_DriveOrig(uint32_t ecxv, uint32_t edxv, void* obj, uint32_t a2, uint32_t a3) {
    uint32_t r;
    __asm {
        push a3
        push a2
        push obj
        mov  ecx, ecxv
        mov  edx, edxv
        mov  eax, 0x00579790
        call eax
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x00579790, 17, FUN_00579790) {
    lab::MockVT vt;
    vt.set(6, (void*)&F9790_Slot6);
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
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t ecxv = c.rng.u32(), edxv = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return F9790_DriveOrig(ecxv, edxv, o, a2, a3); },
                  [&] { return h2::impl::FUN_00579790((void*)(uintptr_t)ecxv, (void*)(uintptr_t)edxv, o, a2, a3); });
    }
}

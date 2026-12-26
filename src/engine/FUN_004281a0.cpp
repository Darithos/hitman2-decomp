// FUN_004281a0 -- 0x004281A0 -- vtable method (data ref 0x0063F5D4): like FUN_00428160 but forwards to 0x00428850 on the sub-object at this+0x1C.
//
//   uint32_t __thiscall FUN_004281a0(void* this, uint32_t a1, void* a2, uint32_t a3);    // RET 0xC: three stack arguments a1, a2, a3; no direct caller (vtable slot only)
//
//   w = a2->0x54
//   ecxv = w ? *(uint32_t*)(*(void**)(w + 0xC) + 0x23) : 0x200002          // unaligned dword read through two pointers
//   edxv = a2->0x3C                                                          // loaded AFTER the branch here (the reads have no side effects)
//   r1 = 0x005BF820(ECX = ecxv, EDX = edxv)                                  // register convention, no stack argument (ECX and EDX are both read), full EAX on every path
//   return 0x00428850(this->0x1C /*ECX, re-read after the call*/, a1, a2, a3, r1);   // __thiscall, RET 0x10 = FOUR stack arguments (a1 pushed last = first), EAX at the call = r1
//
// Callee-EAX (R1): 0x00428850 returns with `xor eax,eax` on one path and with EAX as it computed it on the others (not all of them end in a full write), so the call goes through a naked thunk
// that loads ECX and EAX = r1 like the original (F81A0_Call4); the lab mock is a naked pass-through. 0x005BF820 writes the full EAX on all its paths.
// Verified in the function lab (tests/lab/FUN_004281a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push s3 ; push s2 ; push s1 ; push s0 ; call fn      (fn = the lab-resolvable address of a __thiscall callee with RET 0x10)
__declspec(naked) uint32_t __stdcall F81A0_Call4(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*s0*/, uint32_t /*s1*/, uint32_t /*s2*/, uint32_t /*s3*/) {
    __asm {
        push dword ptr [esp + 1Ch]
        push dword ptr [esp + 1Ch]
        push dword ptr [esp + 1Ch]
        push dword ptr [esp + 1Ch]
        mov  ecx, [esp + 18h]
        mov  eax, [esp + 1Ch]
        mov  edx, [esp + 14h]
        call edx
        ret  1Ch
    }
}
} // namespace

uint32_t __fastcall FUN_004281a0(void* self, void* /*edx*/, uint32_t a1, void* a2, uint32_t a3) {
    void* const w = h2::rdp(a2, 0x54);
    uint32_t ecxv;
    if (w) {
        void* const q = h2::rdp(w, 0xC);
        ecxv = h2::rd<uint32_t>(q, 0x23);
    } else {
        ecxv = 0x200002u;
    }
    const uint32_t edxv = h2::rd<uint32_t>(a2, 0x3C);
    const uint32_t r1 = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005BF820))(ecxv, edxv);
    return F81A0_Call4(h2::resolveCall(0x00428850), h2::rdp(self, 0x1C), r1, a1, reinterpret_cast<uint32_t>(a2), a3, r1);
}

} // namespace h2::impl

// FUN_004281e0 -- 0x004281E0 -- vtable method (data ref 0x0063F5D8): classify an item with 0x005BF820 and ask the sub-object at this+0x1C a yes/no question through 0x00428A40.
//
//   uint32_t __thiscall FUN_004281e0(void* this, uint32_t a1, void* a2);    // RET 8: two stack arguments a1, a2; no direct caller (vtable slot only)
//
//   w = a2->0x54 ;  edxv = a2->0x3C
//   ecxv = w ? *(uint32_t*)(*(void**)(w + 0xC) + 0x23) : 0x200002          // unaligned dword read through two pointers
//   r1 = 0x005BF820(ECX = ecxv, EDX = edxv)                                  // register convention, no stack argument (ECX and EDX are both read), full EAX on every path
//   return 0x00428A40(this->0x1C /*ECX, re-read after the call*/, a1, a2, r1);   // __thiscall-looking, RET 0xC = THREE stack arguments (a1 pushed last = first); the callee ignores ECX
//                                                                                //   (it loads its first stack argument into ECX) but the original sets it, so it is set here too
//
// Callee-EAX (R1): 0x00428A40 returns `xor al,al` / `mov al,1` only (it writes only AL): the original's EAX = (r1 & 0xFFFFFF00) | al, with EAX = r1 at the call. The call goes through a naked thunk
// that loads ECX and EAX = r1 (F81E0_Call3); the lab mock is a naked pass-through.
// Verified in the function lab (tests/lab/FUN_004281e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push s2 ; push s1 ; push s0 ; call fn      (fn = the lab-resolvable address of a callee with RET 0xC)
__declspec(naked) uint32_t __stdcall F81E0_Call3(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*s0*/, uint32_t /*s1*/, uint32_t /*s2*/) {
    __asm {
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        mov  ecx, [esp + 14h]
        mov  eax, [esp + 18h]
        mov  edx, [esp + 10h]
        call edx
        ret  18h
    }
}
} // namespace

uint32_t __fastcall FUN_004281e0(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    void* const w = h2::rdp(a2, 0x54);
    const uint32_t edxv = h2::rd<uint32_t>(a2, 0x3C);
    uint32_t ecxv;
    if (w) {
        void* const q = h2::rdp(w, 0xC);
        ecxv = h2::rd<uint32_t>(q, 0x23);
    } else {
        ecxv = 0x200002u;
    }
    const uint32_t r1 = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005BF820))(ecxv, edxv);
    return F81E0_Call3(h2::resolveCall(0x00428A40), h2::rdp(self, 0x1C), r1, a1, reinterpret_cast<uint32_t>(a2), r1);
}

} // namespace h2::impl

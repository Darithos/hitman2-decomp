// FUN_00410b80 -- 0x00410B80 -- sysinput.cpp: look up an object through 0x00410780 (ECX passed through from the caller) and, when found, hand it a 3-dword record through its slot 7.
//
//   uint32_t __fastcall FUN_00410b80(void* ecx, void* edx, uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // RET 0x10, four stack args; ECX is NOT read by this function but is the
//                                                                  // receiver of the callee 0x00410780 (which reads it first): a register-convention pass-through. EAX = 0 (not found) or (r7 & 0xFFFFFF00) | 1
//
//   o = 0x00410780(ECX, 2, a);                            // thiscall, two stack args (RET 8), the caller's ECX unchanged; result tested in full (`test eax,eax`)
//   if (o == 0) return 0;                                 // `xor al,al` with EAX already 0 -> 0
//   s = { b, c, d };                                      // 12-byte local (`sub esp,0xC`), filled in the original's order: s0 = b, s2 = d, s1 = c
//   r7 = o.vf7(0x00040001, &s);                           // call [vt+0x1C] = slot 7, two stack args; EAX = o at the call
//   return (r7 & 0xFFFFFF00) | 1;                         // `mov al,1`
//
// Callee-EAX (R1): the slot is entered with EAX = o and may return without writing EAX, so it is called through a naked preload thunk. The vtable of o's class is not named here (o comes from
// the lookup); mock arity (2 stack args) is read from the pushes. No direct caller read (callers not checked): the convention is from the asm (ECX unread but forwarded).
// Verified in the function lab (tests/lab/FUN_00410b80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[eax] ; push 0x40001 ... call [edx+0x1C]   (ECX = EAX = o, stack: (0x40001, &s))
__declspec(naked) uint32_t __stdcall F0b80_Call7(void* /*o*/, void* /*s*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [eax]
        push ecx
        push 0x40001
        mov  ecx, eax
        call dword ptr [edx + 0x1C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00410b80(void* ecx, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    void* const o = reinterpret_cast<void*>(h2::callThis<uint32_t>(0x00410780, ecx, 2u, a));
    if (o == nullptr) return 0u;
    uint32_t s[3];
    s[0] = b;
    s[2] = d;
    s[1] = c;
    return (F0b80_Call7(o, s) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

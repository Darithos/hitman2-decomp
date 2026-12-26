// FUN_005fb560 -- 0x005FB560 -- ask the sub-object at this+4 (vf1, one argument 0) for a pointer, and make the field at (result - 4 + 0x20) hold the dword stored at g_pSysInterface+0x38.
//
//   uint32_t __thiscall FUN_005fb560(void* this);         // plain RET, no stack argument (caller 0x005EE994: `mov ecx,[ecx+0x49fc] ; ... call`, then `mov esi,eax` = the result is used as a pointer)
//
//   r   = [this+4]->vf1(0);                    // call [vt+4], ONE stack argument (push 0; callee pops it), ECX = the sub-object
//   p   = [0x006643D8];                        // .rdata constant = 0x006A8C64 (the ADDRESS of g_pSysInterface)
//   src = [p] + 0x38;                          // [p] = g_pSysInterface (a read through the constant pointer: not a direct global operand)
//   dst = (r - 4) + 0x20;
//   if (dst != src) [dst] = [src];
//   return r - 4;
// EAX AT THE RET: all of EAX (`sub eax,4` on the call's result). The virtual call is entered with EAX = the vtable pointer (`mov eax,[ecx]`) and a callee may return without writing EAX,
// so it goes through a naked preload thunk (callee-EAX rule). The test fixture declares g_pSysInterface (0x006A8C64) as a pointer global because the original reads it.
// Verified in the function lab (tests/lab/FUN_005fb560.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 0 ; call [eax+4]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5560_Call1(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0
        call dword ptr [eax + 4]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005fb560(void* self, void* /*edx*/) {
    const uint32_t r = F5560_Call1(h2::rdp(self, 4));
    const void* p = h2::gp(0x006643D8);                                   // .rdata: the address of g_pSysInterface
    const uint32_t src = h2::rd<uint32_t>(p, 0) + 0x38u;                  // [p] = g_pSysInterface
    const uint32_t res = r - 4u;
    const uint32_t dst = res + 0x20u;
    if (dst != src) {
        const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), 0);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), 0, v);
    }
    return res;
}

} // namespace h2::impl

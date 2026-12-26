// FUN_005ebb30 -- 0x005EBB30 -- run FUN_005ee950 on this unless the global at 0x006CB060 is non-zero; returns true.
//
//   uint32_t __thiscall FUN_005ebb30(void* this);                   // plain RET, no stack argument; vtable data reference only (0x006614CC); ECX is handed on unchanged to 0x005EE950
//
//   g = [0x006CB060] ;                                              // one read of the global
//   if (g == 0) FUN_005ee950(this) ;                                // call 0x005EE950: __thiscall, no stack argument, plain RET (read from its asm); EAX = 0 (= g) at the call
//   mov al,1 ; return                                               // only AL is written
// EAX AT THE RET: ((g != 0 ? g : EAX of 0x005EE950) & 0xFFFFFF00) | 1. 0x005EE950 ends in `mov al,1` and its upper bits come from a virtual call it makes, and a callee may hand back the
// EAX it was entered with (0 here): the call goes through a naked preload thunk (EAX = 0, ECX = this). No entryEax: EAX is overwritten by the first instruction.
// Global read: 0x006CB060 (a dword, a value, not a pointer).
// Verified in the function lab (tests/lab/FUN_005ebb30.cpp): 0x005EE950 is a naked EAX pass-through mock. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,self ; mov eax,eaxIn ; call edx   (a __thiscall callee without stack arguments that may return without writing EAX)
__declspec(naked) uint32_t __stdcall F5ebb30_CallEax0(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005ebb30(void* self, void* /*edx*/) {
    uint32_t r = h2::g<uint32_t>(0x006CB060);
    if (r == 0u) r = F5ebb30_CallEax0(h2::resolveCall(0x005EE950), self, r);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

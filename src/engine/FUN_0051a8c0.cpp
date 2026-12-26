// FUN_0051a8c0 -- 0x0051A8C0 -- ZHITMAN2: ask the helper object at this+0x1150 (any class) its virtual slot 5 (+0x14, no stack argument) and return whether the answer is non-zero; false when there is no helper.
//
//   uint32_t __thiscall FUN_0051a8c0(void* this);        // plain RET, no stack argument (caller 0x00571CF6: `call`, nothing pushed)
//
//   h = [this+0x1150] ;  if (!h) return (callerEAX & 0xFFFFFF00) | 0 ;          // `xor al,al`: only AL is written on this path
//   r = h.vf5() ;                                                               // `mov eax,[ecx] ; call [eax+0x14]`, ECX = h, EAX = h's vtable pointer at the call
//   return r != 0 ;                                                             // `neg eax ; sbb eax,eax ; neg eax` = all of EAX is 0 or 1, derived from the FULL 32-bit r
//
// EAX AT THE RET: null helper -> the caller's EAX with AL cleared: `uint32_t entryEax` (the hook stub passes the caller's EAX in EDX). Non-null -> exactly 0 or 1, and the test is on the
// WHOLE EAX the callee leaves: a callee that returns without writing EAX hands back the vtable pointer (non-zero), one that writes only AL leaves vtable-pointer bits 8..31 behind. The
// callee is a virtual call through a loaded pointer (any class), so it goes through a naked thunk that enters it with EAX = the vtable pointer, as the original does.
// Verified in the function lab (tests/lab/FUN_0051a8c0.cpp; leaky naked slot mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+off]   -- a virtual method with no stack argument that may return without writing EAX (EAX = eaxIn at the call).
__declspec(naked) uint32_t __stdcall F8C0_VCallEax0(uint32_t /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0051a8c0(void* self, uint32_t entryEax) {
    const void* const helper = h2::rdp(self, 0x1150);
    if (helper == nullptr) return entryEax & 0xFFFFFF00u;
    const uint32_t obj = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(helper));
    const uint32_t r = F8C0_VCallEax0(obj, 0x14u, h2::rd<uint32_t>(helper, 0));
    return r != 0u ? 1u : 0u;
}

} // namespace h2::impl

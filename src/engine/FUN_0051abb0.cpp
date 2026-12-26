// FUN_0051abb0 -- 0x0051ABB0 -- ZHITMAN2 (caller 0x0051ADB7 in ZHITMAN2_ApplyDamage): when the dword at the unaligned offset +0x1155 is non-zero, call this.vf71(that dword, word [this+0xFFE], 0).
//
//   uint32_t __thiscall FUN_0051abb0(void* this);        // plain RET, no stack argument
//
//   a = *(uint32_t*)(this+0x1155) ;  if (a == 0) return 0 ;                      // `mov eax,[ecx+0x1155] ; test eax,eax ; jz ret`: EAX = 0 (all of it)
//   return this.vf71(a, (uint16_t)[this+0xFFE], 0) ;                              // `call [edx+0x11c]`, edx = [this], THREE stack args (the ZHITMAN2 slot is 0x0043E460, RET 0xC), ECX = this
//
// EAX AT THE RET: 0 on the early path; otherwise the virtual callee's EAX untouched. The slot may be overridden by a subclass and may return without writing EAX, and EAX at the call is the
// value `a` (the `mov eax,[ecx+0x1155]` result, nothing writes it before the call), so the call goes through a naked thunk that enters the callee with EAX = a.
// Verified in the function lab (tests/lab/FUN_0051abb0.cpp; leaky naked slot mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; push a0 ; mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+off]   -- THREE stack arguments (a0 = first C argument); EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall FABB0_VCallEax3(uint32_t /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/, uint32_t /*a0*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, [esp + 16]
        mov  edx, [ecx]
        add  edx, [esp + 20]
        mov  eax, [esp + 24]
        call dword ptr [edx]
        ret  24
    }
}
} // namespace

uint32_t __fastcall FUN_0051abb0(void* self, void* /*edx*/) {
    const uint32_t a = h2::rd<uint32_t>(self, 0x1155);
    if (a == 0u) return 0u;
    const uint32_t w = h2::rd<uint16_t>(self, 0xFFE);
    return FABB0_VCallEax3(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 0x11Cu, a, a, w, 0u);
}

} // namespace h2::impl

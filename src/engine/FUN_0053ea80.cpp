// FUN_0053ea80 -- 0x0053EA80 (46 bytes) -- ingamemap: slot 6 of the table at 0x0065B258 (the dword 0x0065B270): run 0x0043BC30(p) on this; when it reports
// success (AL != 0), call p's slot 6 with (this + 0x18, 0x804) and return AL = 1. (Same shape as FUN_0053ea50 with another callee and slot.)
//
//   uint32_t __thiscall FUN_0053ea80(void* this, void* p);   // RET 4; reads ECX (`mov esi,ecx` before any write of ECX). Referenced only as data (no direct caller).
//
//   r = 0x0043BC30(this /*ECX*/, p) ;             // __thiscall, RET 4: one argument
//   if (!(uint8_t)r) return r ;                   // EAX = 0x0043BC30's EAX (DEAD with the real callee: its single exit is `mov al,1 ; ret 4`)
//   v = p->vf6(this + 0x18, 0x804) ;              // `call [eax+0x18]`: slot 6 = 0x18/4 of p's vtable (receiver unknown: an argument)
//   return (v & 0xFFFFFF00) | 1 ;                 // `mov al,1`: bits 8..31 are slot 6's EAX
// Pop count of slot 6: 8 from the frame (rule (az)): after the call only `pop edi ; mov al,1 ; pop esi ; ret 4` follow, which restore EDI / ESI only when the
// call popped its two pushed dwords.
// Callee-EAX: slot 6's EAX reaches bits 8..31 of ours, so the call goes through a naked preload thunk that enters the slot with EAX = p's vtable pointer (the
// original's `mov eax,[edi]`). 0x0043BC30 always writes AL = 1, so its result only matters on the dead path.
// No globals. Verified in the function lab (tests/lab/FUN_0053ea80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall slot 6 (2 stack args, the slot pops them) entered with EAX = the vtable pointer, like the original.
__declspec(naked) uint32_t __fastcall F53EA80_Vf6(void* /*self*/, void* /*edx*/, void*, uint32_t) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x18]
    }
}
} // namespace

uint32_t __fastcall FUN_0053ea80(void* self, void* /*edx*/, void* p) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, p);
    if (static_cast<uint8_t>(r) == 0) return r;
    const uint32_t v = F53EA80_Vf6(p, nullptr, static_cast<uint8_t*>(self) + 0x18, 0x804u);
    return (v & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// FUN_00416bb0 -- 0x00416BB0 (53 bytes) -- cconfiguration: slot 3 of the table at 0x0063BEB8 (the dword 0x0063BEC4): run 0x00413F30(p) on this, then
// p->0x0042BE60(this + 0x1FA0), then this's own slots 59 and 60; returns slot 60's result.
//
//   uint32_t __thiscall FUN_00416bb0(void* this, void* p);   // RET 4; reads ECX (`mov esi,ecx` before any write of ECX). Referenced only as data (no direct caller).
//
//   0x00413F30(this /*ECX*/, p) ;                 // __thiscall, RET 4: one argument (result unused)
//   0x0042BE60(p /*ECX*/, this + 0x1FA0) ;        // __thiscall, RET 4: one argument (result unused)
//   this->vf59() ;                                // `call [edx+0xEC]`: slot 59 = 0xEC/4 of this's vtable (no argument)
//   return this->vf60() ;                         // `call [eax+0xF0]`: slot 60 = 0xF0/4 (no argument); EAX = its result
// Pop counts of slots 59 / 60: 0 from the frame (rule (az)): no push precedes either call and `pop edi ; pop esi ; ret 4` follow the second one.
// Receiver: this's own vtable; no constructor storing it is known for this new row (receiver class unknown, slots 59 / 60).
// EAX = slot 60's result: callee-EAX rule: the call goes through a naked preload thunk that enters the slot with EAX = the vtable pointer (the original's
// `mov eax,[esi]` just before it).
// No globals. Verified in the function lab (tests/lab/FUN_00416bb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall slot 60 (no stack argument) entered with EAX = the vtable pointer, like the original.
__declspec(naked) uint32_t __fastcall F416BB0_Vf60(void* /*self*/, void* /*edx*/) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0xF0]
    }
}
} // namespace

uint32_t __fastcall FUN_00416bb0(void* self, void* /*edx*/, void* p) {
    h2::callThis<uint32_t>(0x00413F30, self, p);
    h2::callThis<uint32_t>(0x0042BE60, p, static_cast<uint8_t*>(self) + 0x1FA0);
    h2::vcall<void>(self, 59);
    return F416BB0_Vf60(self, nullptr);
}

} // namespace h2::impl

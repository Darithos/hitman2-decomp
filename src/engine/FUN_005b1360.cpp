// FUN_005b1360 -- 0x005B1360 -- CCom slot 3 (vtable 0x0063B2C0 +0xC, a data reference only): reset the object: clear its buffer helper, reset the embedded list object, rewind the
// write pointer to the start of the 0x4000-byte buffer.
//
//   uint32_t __thiscall FUN_005b1360(void* this);     // plain RET, no stack argument (it is called through the vtable with ECX = this)
//
//   0x005B0620(this + 0x40B4, 0, 0x4000);             // __thiscall, RET 8: pushes 0x4000 then 0 -> (a1 = 0, a2 = 0x4000); result dropped
//   sub = this + 0x4008;                              // embedded object (constructed by 0x005AE590, vtable 0x0063B438)
//   r   = sub->vf3();                                 // `mov eax,[esi+0x4008] ; lea ecx,[esi+0x4008] ; call [eax+0xC]`, no stack argument (target 0x005ADF70, plain RET)
//   this->[0x4004] = this + 4;                        // the buffer start
//   return r;                                         // EAX = the slot's result, untouched
//
// EAX AT THE RET (callee-EAX rule): the original's EAX at the slot call is the embedded object's VTABLE POINTER, and the target 0x005ADF70 returns WITHOUT writing EAX when its
// list is empty (it only loops over `[esi+4]` nodes calling vf25), handing that vtable pointer back; otherwise it returns the last vf25 call's result. A plain call would return
// whatever the compiler had in EAX, so the call goes through a naked thunk that loads ECX = sub and EAX = [sub] first.
// Verified in the function lab (tests/lab/FUN_005b1360.cpp; the slot mock is a naked EAX pass-through that sometimes returns its entry EAX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, sub ; mov eax, [ecx] ; call [eax+0xC] ; ret 4   -- EAX = the vtable pointer at the call, like the original
__declspec(naked) uint32_t __stdcall FUN_005b1360_CallSlot3(void* /*sub*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0xC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005b1360(void* self, void* /*edx*/) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x005B0620, base + 0x40B4, 0u, 0x4000u);
    const uint32_t r = FUN_005b1360_CallSlot3(base + 0x4008);
    h2::wr<uint32_t>(self, 0x4004, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(base)) + 4u);
    return r;
}

} // namespace h2::impl

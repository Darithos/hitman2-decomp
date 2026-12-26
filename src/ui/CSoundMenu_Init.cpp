// CSoundMenu_Init -- 0x005501C0 -- Init of CSoundMenu (vtable slot 32 of the vtable 0x0065C3C8 that the constructor stores at 0x005520E1; no direct caller): run the base init
// 0x0054BD70, the menu's own 0x00550100 and 0x0054BEC0, then tell the child window at this+0x6E to take a flag (virtual slot 48, argument 1).
//
//   uint32_t __thiscall CSoundMenu_Init(void* this, uint32_t a1, uint32_t a2);    // RET 8; EAX = whatever the slot-48 method of the child object leaves (see below)
//
//   0x0054BD70(this, a1, a2);        // __thiscall, RET 8 (259 bytes, reads ECX first); `push edi ; push eax ; mov esi,ecx ; call`; result dead
//   0x00550100(this, a2);            // __thiscall, RET 4; result dead
//   r = 0x0054BEC0(this);            // __thiscall, no stack argument, plain RET (`sub esp,0x14 ; ... ret`); its result stays in EAX
//   child = [this + 0x6E];           // re-read after the calls, like the original (`mov ecx,[esi+0x6e]`)
//   return child->vf048(1);          // `mov edx,[ecx] ; push 1 ; call [edx+0xc0]` (disp 0xC0 / 4 = 48); RET 4 of every known slot-48 target (data/vtables_raw.json: 0x0043D200, 0x004654A0,
//                                    // 0x005AF310, 0x004B9640, 0x004BF610, 0x004C20B0, 0x004C40C0, 0x00592A20; the pops are also forced by the caller: nothing cleans the pushed 1)
//
// Callee-EAX (strict rule): the final virtual call's result IS our EAX, and its target can be a method that returns without writing EAX (0x004BF610 writes only AL on one path,
// the others end in calls). Then EAX is what it was at the call: the result r of 0x0054BEC0 (nothing in between touches EAX: `mov ecx,[esi+0x6e] ; mov edx,[ecx] ; push 1`). The call
// therefore goes through a naked thunk that loads ECX = child, EAX = r, EDX = vtable like the original. 0x0054BEC0 itself starts `mov eax,[esi]`, so the EAX of our caller never reaches us.
// Verified in the function lab (tests/lab/CSoundMenu_Init.cpp), the slot-48 mock being a naked EAX pass-through. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; mov edx,[ecx] ; push a1 ; call [edx+0xC0]   -- the child's slot 48 (RET 4), entered with the EAX the original had.
__declspec(naked) uint32_t __stdcall CSoundMenu_Init_CallVf48(uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 12]       // a1
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        mov  edx, [ecx]
        call dword ptr [edx + 0C0h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CSoundMenu_Init(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x0054BD70, self, a1, a2);
    h2::callThis<uint32_t>(0x00550100, self, a2);
    const uint32_t r = h2::callThis<uint32_t>(0x0054BEC0, self);
    const void* child = h2::rdp(self, 0x6E);
    return CSoundMenu_Init_CallVf48(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(child)), r, 1u);
}

} // namespace h2::impl

// CDoorBase::Init -- 0x004CDAB0 -- (vtable 0x00652C98 slot 5: 0x652C98 + 0x14 = 0x00652CAC) initialise a door base from a script record: base init, read the inputs, then call virtual slot 11
// with the record's integer value.
//
//   uint32_t __thiscall CDoorBase_Init(void* this, void* dbread);      // RET 4; EAX = the result of the slot-11 call
//
//   0x004CC9E0(this, dbread);              // __thiscall, RET 4 (base init)
//   0x004CD6F0(this, dbread);              // __thiscall, RET 4 (ReadInputs)
//   n = 0x005C1330(dbread);                // __thiscall (ECX = dbread), no stack argument: DBREAD::operator int, EAX = the integer
//   return this.vf11(n);                   // call [[this]+0x2C] (slot 11 of the stored vtable 0x00652C98 = 0x652CC4 = 0x005A0E2D; the derived vtable 0x00652D84 holds 0x004D0770 there,
//                                          // RET 4); ECX = this, EAX = n at the call
//
// PS2 twin (004CDAB0.ps2.c): ZOpeningBase::Init(this); ReadInputs(this, dbread); n = (int)dbread; this->vf(this, n): the same three calls and the same shape.
// Callee-EAX: the result of the slot-11 call is the function's EAX and a virtual callee may return without writing EAX: the call goes through a naked thunk that enters the slot with ECX = this,
// EAX = n (the 0x005C1330 result, still in EAX when the original pushes it) and EDX = the vtable, exactly like the original. 0x005C1330 itself writes EAX on every path.
// Verified in the function lab (tests/lab/CDoorBase_Init.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,n ; mov edx,[ecx] ; push eax ; call [edx+0x2C]   (slot 11, one stack argument popped by the callee)
__declspec(naked) uint32_t __stdcall CDoorBase_Init_CallSlot11(void* /*obj*/, uint32_t /*n*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 2Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CDoorBase_Init(void* self, void* /*edx*/, uint32_t dbread) {
    h2::callThis<uint32_t>(0x004CC9E0, self, dbread);
    h2::callThis<uint32_t>(0x004CD6F0, self, dbread);
    const uint32_t n = h2::callThis<uint32_t>(0x005C1330, reinterpret_cast<const void*>(static_cast<uintptr_t>(dbread)));
    return CDoorBase_Init_CallSlot11(self, n);
}

} // namespace h2::impl

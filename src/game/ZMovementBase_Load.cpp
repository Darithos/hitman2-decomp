// ZMovementBase_Load -- 0x00458160 -- ZMovementBase::Load(ZLoadGame*): read the float at this+0xC from the save stream (`stream >> (float*)(this+0xC)` = 0x0042BDE0), notify through virtual slot 8
// (+0x20, no arguments) and report success: `mov al,1`. Called by the Load functions 0x004584C9 / 0x004587E9 (derived classes) and from vtables.
//
//   uint32_t __thiscall ZMovementBase_Load(void* this, void* stream);   // RET 4; EAX = (r2 & 0xFFFFFF00) | 1, r2 = the result of the slot-8 call (`mov al,1` writes ONLY AL)
//
//   r1 = 0x0042BDE0(stream, this + 0xC);                // __thiscall, ECX = stream, one stack argument (RET 4); EAX at the call = this+0xC (`lea eax,[esi+0xC] ; push eax`); it ends `mov eax,esi` (full EAX)
//   r2 = this.vf8();                                    // `mov edx,[esi] ; mov ecx,esi ; call [edx+0x20]`, no stack argument; EAX AT THE CALL = r1; the callee may leave EAX alone or write only AL/AX
//   return (r2 & 0xFFFFFF00) | 1;
//
// Callee-EAX (stricter rule): the virtual call goes through a naked preload thunk that enters the slot with EAX = r1, ECX = this, EDX = the vtable. The slot-8 targets of the vtables that hold this
// function are 0x00404C80 (a bare `ret`: EAX untouched), 0x0045B0D0 and 0x0052B8D0 (RET 0, EAX = the result of their own virtual call); a subclass may override it, so the upper 24 bits of the
// result are whatever the slot leaves.
// Verified in the function lab (tests/lab/ZMovementBase_Load.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[esp+8] ; mov edx,[ecx] ; call [edx+0x20]    (ECX = obj, EAX = eaxIn, EDX = the vtable pointer)
__declspec(naked) uint32_t __stdcall ZMovementBase_Load_Call8(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 20h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZMovementBase_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0xC);
    const uint32_t r2 = ZMovementBase_Load_Call8(self, r1);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

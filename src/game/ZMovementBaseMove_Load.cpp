// ZMovementBaseMove::Load -- 0x004587E0 -- load the movement state: the ZMovementBase part (0x00458160), then the three ZAnimDefsList members at +0x20, +0x94, +0x108 through their vtable slot 3.
//
//   uint32_t __thiscall ZMovementBaseMove_Load(void* this, void* stream);      // RET 4 (vtable 0x00646720 and callers 0x0045962A / 0x00529389 `Load`); EAX = (EAX after the last slot-3 call & 0xFFFFFF00) | 1
//
//   0x00458160(this, stream);                  // __thiscall, RET 4 (ZMovementBase::Load), result ignored
//   (this+0x20)->vf3(stream);                  // call [vt+0xC], one stack argument; the vtable pointer is in EAX at the call
//   (this+0x94)->vf3(stream);                  // EDX = the vtable pointer, EAX = the result of the previous slot call
//   (this+0x108)->vf3(stream);                 // EAX = the vtable pointer again; the result of THIS call stays in EAX: `mov al,1` then replaces only AL
//   return (r3 & 0xFFFFFF00) | 1;
//
// Slot 3 of the ZAnimDefsList vtable 0x00646600 is 0x00457A40 (`ret 4`); a subclass could override it, so all three calls go through naked thunks that enter the slot with the original's EAX
// (the lab mocks sometimes return their entry EAX or write only AL). The earlier results are dead.
// Verified in the function lab (tests/lab/ZMovementBaseMove_Load.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push stream ; call [eax+0xC]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZMovementBaseMove_Load_CallA(void* /*obj*/, void* /*stream*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0Ch]
        ret  8
    }
}
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push stream ; call [edx+0xC]      (EAX = the previous call's result at the call)
__declspec(naked) uint32_t __stdcall ZMovementBaseMove_Load_CallB(void* /*obj*/, void* /*stream*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 12]
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0Ch]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMovementBaseMove_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00458160, self, stream);
    const uint32_t r1 = ZMovementBaseMove_Load_CallA(p + 0x20, stream);
    ZMovementBaseMove_Load_CallB(p + 0x94, stream, r1);
    const uint32_t r3 = ZMovementBaseMove_Load_CallA(p + 0x108, stream);
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

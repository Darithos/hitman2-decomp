// ZHM2MovementBaseMove_Load -- 0x00529380 -- ZHM2MovementBaseMove::Load: the ZMovementBaseMove part (0x004587E0), then the ZAnimDefsList member at +0x4E0 through its vtable slot 3 (Load).
//
//   uint32_t __thiscall ZHM2MovementBaseMove_Load(void* this, void* stream);      // RET 4 (vtable slot, no direct caller); EAX = (EAX after the slot-3 call & 0xFFFFFF00) | 1
//
//   0x004587E0(this, stream);                  // __thiscall, one stack argument, RET 4 (ZMovementBaseMove::Load), result ignored
//   (this+0x4E0)->vf3(stream);                // call [vt+12], one stack argument (the slot's RET 4: ZAnimDefsList vtable 0x00646600, slot 3 = 0x00457A40); the vtable pointer is in EAX at the call
//   return (r & 0xFFFFFF00) | 1;               // `mov al,1` replaces only AL: the upper bits are the slot call's result
//
// The slot call goes through a naked thunk that enters the slot with the original's EAX (the vtable pointer): a subclass can override the slot, the lab mock sometimes returns its entry EAX or only AL.
// Verified in the function lab (tests/lab/ZHM2MovementBaseMove_Load.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push stream ; call [eax+12]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZHM2MovementBaseMove_Load_Call(void* /*obj*/, void* /*stream*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 12]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHM2MovementBaseMove_Load(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004587E0, self, stream);
    const uint32_t r = ZHM2MovementBaseMove_Load_Call(static_cast<uint8_t*>(self) + 0x4E0, stream);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// ZAnimSequence::StopSequence -- 0x004B2610 -- run the sequence to its post state (0x004B25B0), clear flag 0x10 through vtable slot 23, mark it stopped (byte this+0x91 = 0).
//
//   uint32_t __thiscall ZAnimSequence_StopSequence(ZAnimSequence* this);   // plain RET, no stack argument (callers: 0x004B2684 `mov ecx,esi ; pop esi ; jmp`, ECX = this)
//
//   0x004B25B0(this);                       // thiscall, no stack argument, plain RET (it pushes [this+0x7c] and [this+0x78] for 0x004B2250); result discarded
//   r = this->vf23(0x10, 0);                // call [vt+0x5C], pushes 0 then 0x10 (C order: 0x10, 0); target 0x0042C3A0 (RET 8) for ZAnimSequence; ECX = this
//   byte[this+0x91] = 0;
//   return r;                               // EAX AT THE RET: the virtual call's result (`mov byte ptr` and `pop esi` leave EAX alone)
// Callee-EAX rule: the vtable is re-read after the first call (`mov eax,[esi]`) and EAX = that vtable pointer when slot 23 is entered; a slot target may return without writing EAX (the
// original's EAX is then the vtable pointer) so the call goes through a naked thunk that loads EAX like the original; the lab mocks sometimes return their entry EAX.
// Slot 23 of ZAnimSequence's vtable (0x0064E860) is 0x0042C3A0 (RET 8: two stack arguments, matches the two pushes).
// Verified in the function lab (tests/lab/ZAnimSequence_StopSequence.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,[ecx] ; push 0 ; push 0x10 ; call [eax+0x5C]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZAnimSequence_StopSequence_Vf23(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0
        push 10h
        call dword ptr [eax + 5Ch]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZAnimSequence_StopSequence(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004B25B0, self);
    const uint32_t r = ZAnimSequence_StopSequence_Vf23(self);
    h2::wr<uint8_t>(self, 0x91, 0u);
    return r;
}

} // namespace h2::impl

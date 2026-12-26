// FUN_004b62a0 -- 0x004B62A0 -- MatPosAnim helper (called from Command 0x004B609E and GetObjectRef 0x00490FD8): when the flag is set call this.vf22(0x10), then store the flag byte at this+0xBC.
//
//   uint32_t __thiscall FUN_004b62a0(void* this, uint8_t flag);   // RET 4; EAX = see below; the flag is the LOW BYTE of the stack argument (`mov bl,[esp+8]`)
//
//   if (flag) this.vf22(0x10);                       // call [vt+0x58], one stack argument (slot 22 of the MatPosAnim vtable 0x0064EBA0 set by its constructor 0x004B5670 = 0x0042C2B0, RET 4)
//   *(uint8_t*)(this + 0xBC) = flag;                 // `mov [esi+0xBC],bl` AFTER the call
//
// EAX AT THE RET (callee-EAX rule + entryEax): flag == 0: EAX is never written, so the CALLER's EAX comes back (the hook stub copies it into EDX: `entryEax`). flag != 0: the vf22
// result, and the EAX at the call is the vtable pointer (`mov eax,[esi]`); a slot-22 target can return without writing EAX, so the call goes through a naked thunk that enters it with
// that EAX. EBX / ESI are saved and restored by the original; ours keeps them (the lab checks).
// Verified in the function lab (tests/lab/FUN_004b62a0.cpp), full EAX, a pass-through mock for slot 22. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

namespace {
// mov eax,[ecx] ; push 0x10 ; call [eax+0x58]      (ECX = this, EAX = the vtable pointer at the call; the callee pops its 4 bytes)
__declspec(naked) uint32_t __stdcall F62A0_Vf22(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0x10
        call dword ptr [eax + 058h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004b62a0(void* self, uint32_t entryEax, uint32_t flag) {
    const uint8_t bl = static_cast<uint8_t>(flag);
    uint32_t r = entryEax;
    if (bl != 0) r = F62A0_Vf22(self);
    wr<uint8_t>(self, 0xBC, bl);
    return r;
}

} // namespace h2::impl

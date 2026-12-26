// FUN_0057b6d0 -- 0x0057B6D0 -- registered script method of the Dialog_If interface (data reference 0x0057A640 in addMethodDefinitions; called directly by EnterToggle at 0x0057B672):
// when the flag byte [this+0x76] is set, send a command to the object at [this+0x7D] and toggle the flag byte [this+0x78].
//
//   uint32_t __thiscall FUN_0057b6d0(void* this, uint32_t unused);       // RET 4 (the one pushed argument is never read)
//
//   if ([this+0x76] != 0) {
//       obj = [this+0x7D];                                                // dword at an odd offset (packed class)
//       obj.vf72([this+0x9F], (uint16_t)[this+0xA7], 0);                  // `call [eax+0x120]`, three stack arguments pushed 0, edx, edx (RET 0xC: SendCommand 0x0043E420 in the common class)
//       [this+0x78] = ([this+0x78] == 0);                                 // `mov al,[esi+0x78] ; test al,al ; setz al ; mov [esi+0x78],al`
//   }
//
// EAX AT THE RET (R1 + callee-EAX): only AL is ever written after the entry:
//   flag == 0 : `mov al,[esi+0x76]` (= 0) then `jz` out        -> EAX = (caller's EAX & 0xFFFFFF00)            (`entryEax`: the hook stub passes the caller's EAX in EDX)
//   flag != 0 : EAX = (r & 0xFFFFFF00) | ([this+0x78] == 0), r = what the virtual call left in EAX (`mov al,..` / `setz al` keep bits 8..31)
// The virtual call is made through a naked thunk that enters the callee with the original's ECX = obj, EDX = the first argument and EAX = the vtable pointer (a slot-72 target may return without
// writing EAX: lab mocks do). Slot 72 = displacement 0x120 / 4 of the receiver's own vtable (the receiver is a pointer loaded from the object: any class; 114 of the 115 classes with 73+ slots
// have 0x0043E420 there, RET 0xC; ZWINOBJSPRITEHOLDER has 0x005AE070).
// Verified in the function lab (tests/lab/FUN_0057b6d0.cpp; the original is entered through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; mov edx,a1 ; push a3 ; push a2 ; push a1 ; call [eax+0x120]      (EAX = the vtable pointer, EDX = a1 at the call; the callee pops 12 bytes)
__declspec(naked) uint32_t __stdcall FUN_0057b6d0_Call72(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        mov  edx, dword ptr [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [eax + 0x120]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0057b6d0(void* self, uint32_t entryEax, uint32_t /*unused*/) {
    const uint8_t flag = h2::rd<uint8_t>(self, 0x76);
    uint32_t eax = (entryEax & 0xFFFFFF00u) | flag;                       // mov al,[esi+0x76]
    if (flag != 0) {
        void* const obj = h2::rdp(self, 0x7D);
        const uint32_t w = h2::rd<uint16_t>(self, 0xA7);
        const uint32_t a1 = h2::rd<uint32_t>(self, 0x9F);
        eax = FUN_0057b6d0_Call72(obj, a1, w, 0u);
        const uint8_t toggled = (h2::rd<uint8_t>(self, 0x78) == 0) ? 1u : 0u;
        eax = (eax & 0xFFFFFF00u) | toggled;
        h2::wr<uint8_t>(self, 0x78, toggled);
    }
    return eax;
}

} // namespace h2::impl

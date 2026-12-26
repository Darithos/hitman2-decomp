// FUN_004cc9e0 -- 0x004CC9E0 -- call virtual slot 0 of this (no arguments) and return its result; the one stack argument of the caller is ignored.
//
//   uint32_t __thiscall FUN_004cc9e0(void* this, uint32_t unused);     // RET 4 (the argument is NOT passed on); EAX = the slot-0 result
//
//   mov eax,[ecx] ; call [eax] ; ret 4
//
// Slot 0 of the vtables 0x00652C74 / 0x00652C98 (CDoorBase) is 0x004CCAA0 (`ret`, no stack argument, ECX = this); of the derived vtable 0x00652D84 it is the same
// function (read from the image's .rdata). The callee must pop nothing: a `ret 4` target would pop the return address of this function and crash, so slot 0 is a plain RET everywhere this is called.
// Callee-EAX (R1): EAX at the call is the vtable pointer (`mov eax,[ecx]`) and the callee may return without writing EAX (the slot target 0x004CCAA0 ends in `fnstsw ax`, only AX), so the
// call goes through a naked thunk that enters it with ECX = this and EAX = the vtable pointer, exactly like the original.
// Verified in the function lab (tests/lab/FUN_004cc9e0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax]   (slot 0, no stack argument)
__declspec(naked) uint32_t __stdcall FUN_004cc9e0_CallSlot0(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004cc9e0(void* self, void* /*edx*/, uint32_t /*unused*/) {
    return FUN_004cc9e0_CallSlot0(self);
}

} // namespace h2::impl

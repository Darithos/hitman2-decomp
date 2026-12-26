// FUN_00411ee0 -- 0x00411EE0 -- method of the class with vtable 0x0063BC38 (slot 6; data xref 0x0063BC50): run 0x00410400 and then tail-jump into 0x00412300, both on this.
//
//   uint32_t __thiscall FUN_00411ee0(void* this);   // plain RET; EAX = the EAX 0x00412300 leaves, computed from 0x00410400's result, which is computed from the CALLER's EAX (entryEax)
//
//   r = 0x00410400(this);          // __thiscall, no stack argument, plain RET (releases the owned children of this+4's object)
//   jmp 0x00412300                 // tail call with ECX = this, EAX = r (plain RET, no stack argument; its last step `mov al,[esi+0x3b]` writes only AL)
//
// Callee-EAX (R1), twice: (1) nothing touches EAX between the entry and `call 0x00410400`, and that function has paths that return without writing EAX (`jz` at 0x0041040B / 0x0041042A:
// EAX = the EAX at ITS entry), so EAX at the call is the caller's EAX = entryEax (the hook stub copies the caller's EAX into EDX for functions whose 2nd parameter is named entryEax);
// (2) 0x00412300 is entered with EAX = 0x00410400's result and ends with `mov al,[esi+0x3b]`, i.e. EAX bits 8..31 come from that result or from an import call it makes. Both calls
// therefore go through the naked thunk CallThisEax0 (ECX = this, EAX preloaded). The tail jump is written as call + return: both callees are plain-RET, no stack argument.
// Verified in the function lab (tests/lab/FUN_00411ee0.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall E0_CallThisEax0(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00411ee0(void* self, uint32_t entryEax) {
    const uint32_t r = E0_CallThisEax0(h2::resolveCall(0x00410400), self, entryEax);
    return E0_CallThisEax0(h2::resolveCall(0x00412300), self, r);
}

} // namespace h2::impl

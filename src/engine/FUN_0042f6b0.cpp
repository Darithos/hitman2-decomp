// FUN_0042f6b0 -- 0x0042F6B0 -- (zgeom.h, inline header code) store the class vtable 0x00640300 into [this], then TAIL-JUMP to 0x0043F030: `mov dword ptr [ecx],0x640300 ; jmp 0x0043f030`.
//
//   uint32_t __thiscall FUN_0042f6b0(void* this);       // RET (the callee's RET); no stack argument; EAX = see below
//
// this->vtable = 0x00640300;
// return 0x0043F030(this);        // `jmp 0x0043F030`: ECX = this, no stack arguments, plain RET (0x0043F030 is an SEH-frame function that stores vtable 0x006417B0 and destroys the base part)
//
// EAX AT THE JUMP (ENTRY-EAX): the function never writes EAX, so the original enters 0x0043F030 with the CALLER's EAX. It is loaded into EAX by a small naked thunk before the
// call (FUN_0042f6b0_CallEax0), as the original reaches 0x0043F030; the hook stub copies the caller's EAX into EDX for such functions (the parameter is named entryEax).
// Verified in the function lab (tests/lab/FUN_0042f6b0.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_0042f6b0_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0042f6b0(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0, 0x00640300u);
    return FUN_0042f6b0_CallEax0(h2::resolveCall(0x0043F030), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl

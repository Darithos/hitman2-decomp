// ZBUTTON vtable slot 193 -- 0x004BECD0 -- when this->0x70 == 0x20 return TRUE (AL = 1); otherwise TAIL-JUMP to 0x00486160.
//
//   uint32_t __thiscall ZBUTTON_vf193(ZBUTTON* this, uint32_t arg);             // RET 4; callers read EAX: see below
//
// if (this->0x70 == 0x20) return (<caller's EAX on entry> & 0xFFFFFF00) | 1;      // `mov al,1 ; ret 4`
// return 0x00486160(this, arg);           // `jmp 0x00486160`: TAIL CALL, ECX = this and the stack argument unchanged; the callee is `xor al,al ; ret 4`
//
// EAX AT THE RET (ENTRY-EAX, partial writes on both paths): this function never writes EAX except `mov al,1`, and 0x00486160 writes only AL (`xor al,al`), so bits 8..31
// are the CALLER's EAX on entry in both cases: `entryEax` (the hook stub copies the caller's EAX into EDX for functions whose second parameter is so named).
// Path 1 returns (entryEax & 0xFFFFFF00) | 1; path 2 loads EAX = entryEax in a naked thunk (ZBUTTON_vf193_CallEax1) before the call.
// Verified in the function lab (tests/lab/ZBUTTON_vf193.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a0 ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it) whose EAX at entry matters.
__declspec(naked) uint32_t __stdcall ZBUTTON_vf193_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZBUTTON_vf193(void* self, uint32_t entryEax, uint32_t arg) {
    if (rd<uint32_t>(self, 0x70) == 0x20u) return (entryEax & 0xFFFFFF00u) | 1u;
    return ZBUTTON_vf193_CallEax1(h2::resolveCall(0x00486160), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax, arg);
}

} // namespace h2::impl

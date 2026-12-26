// FUN_004cd6e0 -- 0x004CD6E0 -- a single `jmp 0x004CD690` (doors.cpp): forward to 0x004CD690 with the same ECX and no stack arguments.
//
//   uint32_t __thiscall FUN_004cd6e0(void* this);       // plain RET (the target 0x004CD690 ends in a plain RET and reads no stack argument: `sub esp,0xC` locals only)
//
//   jmp 0x004CD690                                       // tail jump: ECX = this unchanged, EAX = the target's EAX
//
// EAX AT THE RET: whatever 0x004CD690 leaves. 0x004CD690 ends with a virtual call (`call [edx+0xC]` on this+0x6B) whose result stays in EAX, and that slot may
// return without writing EAX, so the CALLER's EAX can come back: `entryEax` (this function itself never writes EAX). The entry EAX is loaded into EAX by a
// naked thunk before the call (FUN_004cd6e0_CallEax0), exactly as the original reaches the callee.
// tail jmp 0x004CD690 as call: target takes no stack args (RET).
// No Ghidra function (main 4bdd4651: the tail target of 0x004D07B0); the authoritative listing is the capstone .asm.
// Verified in the function lab (tests/lab/FUN_004cd6e0.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_004cd6e0_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004cd6e0(void* self, uint32_t entryEax) {
    return FUN_004cd6e0_CallEax0(h2::resolveCall(0x004CD690), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl

// FUN_004d07b0 -- 0x004D07B0 -- adjustor thunk (doors.cpp): `add ecx,0x72 ; jmp 0x004CD6E0`: run 0x004CD6E0 on the sub-object at this+0x72.
//
//   uint32_t __thiscall FUN_004d07b0(void* this);       // plain RET (the target chain 0x004CD6E0 -> 0x004CD690 ends in a plain RET and reads no stack argument)
//
//   jmp 0x004CD6E0 (ECX = this + 0x72)                   // tail jump: EAX = the target's EAX
//
// EAX AT THE RET: whatever 0x004CD6E0 leaves; neither this thunk nor 0x004CD6E0 (a `jmp 0x004CD690`) writes EAX, and 0x004CD690 ends with a virtual call that may
// leave EAX untouched, so the CALLER's EAX can come back: `entryEax`. It is loaded into EAX by a naked thunk before the call (FUN_004d07b0_CallEax0).
// tail jmp 0x004CD6E0 as call: target takes no stack args (RET).
// No Ghidra function of its own (main 4bdd4651 resized it to its real 8 bytes); the authoritative listing is the capstone .asm. Sibling of 0x004D07F0 (same shape, other target).
// Verified in the function lab (tests/lab/FUN_004d07b0.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_004d07b0_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004d07b0(void* self, uint32_t entryEax) {
    return FUN_004d07b0_CallEax0(h2::resolveCall(0x004CD6E0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self) + 0x72u), entryEax);
}

} // namespace h2::impl

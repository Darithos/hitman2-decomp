// FUN_004d07f0 -- 0x004D07F0 -- adjustor thunk (doors.cpp): `add ecx,0x72 ; jmp 0x004CF870`: run 0x004CF870 on the sub-object at this+0x72.
//
//   uint32_t __thiscall FUN_004d07f0(void* this);       // plain RET (the target 0x004CF870 ends in plain RETs only (0x004CFB4F / 0x004CFB95 / 0x004CFC5A / 0x004CFC89,
//                                                        // recursive descent over the exe bytes) and reads no stack argument: `sub esp,0x14` locals only)
//
//   jmp 0x004CF870 (ECX = this + 0x72)                   // tail jump: EAX = the target's EAX
//
// EAX AT THE RET: whatever 0x004CF870 leaves; this thunk never writes EAX and 0x004CF870 ends on paths through virtual calls, so the CALLER's EAX may come back:
// `entryEax`, loaded into EAX by a naked thunk before the call (FUN_004d07f0_CallEax0), exactly as the original reaches the callee.
// tail jmp 0x004CF870 as call: target takes no stack args (RET).
// No Ghidra function of its own (main 4bdd4651 resized it to its real 8 bytes); the authoritative listing is the capstone .asm. Sibling of 0x004D07B0 (same shape, other target).
// Verified in the function lab (tests/lab/FUN_004d07f0.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_004d07f0_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004d07f0(void* self, uint32_t entryEax) {
    return FUN_004d07f0_CallEax0(h2::resolveCall(0x004CF870), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self) + 0x72u), entryEax);
}

} // namespace h2::impl

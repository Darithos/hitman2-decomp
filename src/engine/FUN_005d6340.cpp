// FUN_005d6340 -- 0x005D6340 -- "release (ptr, length)": does nothing when the length is 0, otherwise tail-jumps to 0x005C93B0 with the same two stack arguments.
//
//   uint32_t __thiscall FUN_005d6340(void* this /*unused*/, uint32_t a1 /*ptr*/, uint32_t a2 /*length*/);   // RET 8; callers (8, e.g. 0x005D764E): `mov ecx,edi ; push len ; push ptr ; call`
//
//   if (a2 == 0) return 0;                      // `mov eax,[esp+8] ; test eax,eax ; jz ret` : EAX = 0 (the loaded a2), RET 8
//   return 0x005C93B0(a1, a2);                  // `mov [esp+8],eax` (a store of the same value) ; `jmp 0x005C93B0`: __stdcall(a1, a2), RET 8, reads no ECX
//
// ECX (this) is never read; the jump target (a size-aware free: it loads its own EAX/ECX first, `mov eax,[0x6643CC]`) overwrites EAX at once, so the entry EAX / ECX / EDX do not matter
// and the whole of EAX at the ret is the target's result (the target is called as a normal __stdcall function; its own `RET 8` pops the two arguments we pushed, ours pops the original two).
// Verified in the function lab (tests/lab/FUN_005d6340.cpp: the target is a __stdcall mock reached from the original's jmp site 0x005D634C). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d6340(void* /*self*/, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (a2 == 0u) return 0u;
    return h2::callStd<uint32_t>(0x005C93B0, a1, a2);
}

} // namespace h2::impl

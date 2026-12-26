// FUN_005d6730 -- 0x005D6730 -- like FUN_005d6340 but also does nothing when the POINTER is null: (ptr, length) -> tail jump to 0x005C93B0.
//
//   uint32_t __thiscall FUN_005d6730(void* this /*unused*/, uint32_t a1 /*ptr*/, uint32_t a2 /*length*/);   // RET 8; callers 0x005D6D72, 0x005D6ED7, 0x005D667A: `lea ecx,[..] ; push len ; push ptr ; call`
//
//   if (a1 == 0) return <caller's EAX>;         // `mov edx,[esp+4] ; test edx,edx ; jz ret` : EAX is NOT written on this path -> `entryEax` (the hook stub copies the caller's EAX into EDX)
//   if (a2 == 0) return 0;                      // `mov eax,[esp+8] ; test eax,eax ; jz ret` : EAX = 0
//   return 0x005C93B0(a1, a2);                  // two stores of the same values back to [esp+8] / [esp+4], then `jmp 0x005C93B0` (__stdcall, RET 8, loads its own EAX/ECX first)
//
// ECX is never read. The target overwrites EAX at its first instruction, so its EAX at the ret is entirely its own result. Verified in the function lab (tests/lab/FUN_005d6730.cpp: the original
// is entered through lab::EaxThunk with a random EAX; the target is a __stdcall mock reached from the jmp site 0x005D6748). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d6730(void* /*self*/, uint32_t entryEax, uint32_t a1, uint32_t a2) {
    if (a1 == 0u) return entryEax;
    if (a2 == 0u) return 0u;
    return h2::callStd<uint32_t>(0x005C93B0, a1, a2);
}

} // namespace h2::impl

// CLevelControl::SetActorAnger -- 0x00507B70 -- vtable slot 35 of the CLevelControl vtables: raise the collective anger (a signed dword at +0x24D, an odd offset) to a2 if a2 is larger.
//
//   uint32_t __thiscall CLevelControl_SetActorAnger(void* this, uint32_t a1, int32_t a2);   // RET 8; a1 is never read; EAX = a2 on every path (`mov eax,[esp+8]`, all of EAX)
//
//   if (a2 > (int32_t)[this+0x24D]) [this+0x24D] = a2;        // `cmp eax,[ecx+0x24d] ; jle skip ; mov [ecx+0x24d],eax` : SIGNED compare, unaligned dword
//   return a2;
// No direct caller (vtable slot only): the convention comes from the asm (ECX read first, `ret 8` = two stack arguments, the second one is used).
// Verified in the function lab (tests/lab/CLevelControl_SetActorAnger.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl_SetActorAnger(void* self, void* /*edx*/, uint32_t /*a1*/, int32_t a2) {
    if (a2 > h2::rd<int32_t>(self, 0x24D)) h2::wr<int32_t>(self, 0x24D, a2);
    return static_cast<uint32_t>(a2);
}

} // namespace h2::impl

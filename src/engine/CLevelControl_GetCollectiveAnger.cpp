// CLevelControl::GetCollectiveAnger -- 0x00507B90 -- vtable slot 36 of the CLevelControl vtables: decay the collective anger by one (when positive) and return it.
//
//   uint32_t __thiscall CLevelControl_GetCollectiveAnger(void* this);   // plain RET; EAX = [this+0x24D] re-read after the update (`mov eax,[ecx+0x24d]`, all of EAX)
//
//   v = (int32_t)[this+0x24D];  if (v > 0) [this+0x24D] = v - 1;      // `test eax,eax ; jle skip ; dec eax ; mov [ecx+0x24d],eax` (signed)
//   return [this+0x24D];                                              // loaded again, an unaligned dword
// No direct caller (vtable slot only): the convention comes from the asm (ECX read first, plain `ret`, no stack argument).
// Verified in the function lab (tests/lab/CLevelControl_GetCollectiveAnger.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl_GetCollectiveAnger(void* self, void* /*edx*/) {
    const int32_t v = h2::rd<int32_t>(self, 0x24D);
    if (v > 0) h2::wr<int32_t>(self, 0x24D, v - 1);
    return h2::rd<uint32_t>(self, 0x24D);
}

} // namespace h2::impl

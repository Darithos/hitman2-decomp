// FUN_00555810 -- 0x00555810 (saveinv.cpp, CSaveInventory family, unnamed) -- element address of a CSaveVector-style array: the record at index `i`, or null when `i` is past the count.
//
//   uint32_t __thiscall FUN_00555810(void* this, int i);   // RET 4; EAX = 0, or base + i * 0xB1 (all of EAX)
//
//   if (i > (int)this->0x04) return 0;                      // `cmp eax,[ecx+0x04] ; jle` : SIGNED compare (a negative i passes)
//   return this->0x08 + (uint32_t)i * 0xB1;             // `imul eax,eax,0xB1 ; add eax,edx`, 32-bit wrap
//
// Caller: CSaveInventory::Load / GetHeader (direct calls with ECX = this and one pushed argument).
// Verified in the function lab (tests/lab/FUN_00555810.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00555810(void* self, void* /*edx*/, int32_t i) {
    if (i > h2::rd<int32_t>(self, 0x04)) return 0u;
    return h2::rd<uint32_t>(self, 0x08) + static_cast<uint32_t>(i) * 0xB1u;
}

} // namespace h2::impl

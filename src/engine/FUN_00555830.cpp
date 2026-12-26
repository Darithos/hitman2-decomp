// FUN_00555830 -- 0x00555830 (saveinv.cpp, CSaveInventory family, unnamed) -- element address of a CSaveVector-style array: the record at index `i`, or null when `i` is past the count.
//
//   uint32_t __thiscall FUN_00555830(void* this, int i);   // RET 4; EAX = 0, or base + i * 0x84 (all of EAX)
//
//   if (i > (int)this->0x10) return 0;                      // `cmp eax,[ecx+0x10] ; jle` : SIGNED compare (a negative i passes)
//   return this->0x14 + (uint32_t)i * 0x84;             // `imul eax,eax,0x84 ; add eax,edx`, 32-bit wrap
//
// Caller: CSaveInventory::Load / GetHeader (direct calls with ECX = this and one pushed argument).
// Verified in the function lab (tests/lab/FUN_00555830.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00555830(void* self, void* /*edx*/, int32_t i) {
    if (i > h2::rd<int32_t>(self, 0x10)) return 0u;
    return h2::rd<uint32_t>(self, 0x14) + static_cast<uint32_t>(i) * 0x84u;
}

} // namespace h2::impl

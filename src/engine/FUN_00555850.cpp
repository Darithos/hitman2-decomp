// FUN_00555850 -- 0x00555850 (saveinv.cpp, CSaveInventory family, unnamed) -- element address of a CSaveVector-style array: the record at index `i`, or null when `i` is past the count.
//
//   uint32_t __thiscall FUN_00555850(void* this, int i);   // RET 4; EAX = 0, or base + i * 0x84 (all of EAX)
//
//   if (i > (int)this->0x1C) return 0;                      // `cmp eax,[ecx+0x1C] ; jle` : SIGNED compare (a negative i passes)
//   return this->0x20 + (uint32_t)i * 0x84;             // `imul eax,eax,0x84 ; add eax,edx`, 32-bit wrap
//
// Caller: CSaveInventory::Load / GetHeader (direct calls with ECX = this and one pushed argument).
// Verified in the function lab (tests/lab/FUN_00555850.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00555850(void* self, void* /*edx*/, int32_t i) {
    if (i > h2::rd<int32_t>(self, 0x1C)) return 0u;
    return h2::rd<uint32_t>(self, 0x20) + static_cast<uint32_t>(i) * 0x84u;
}

} // namespace h2::impl

// FUN_00555890 -- 0x00555890 (saveinv.cpp, CSaveInventory family, unnamed) -- element address of a CSaveVector-style array: the record at index `i`, or null when `i` is past the count.
//
//   uint32_t __thiscall FUN_00555890(void* this, int i);   // RET 4; EAX = 0, or base + i * 0xBC (all of EAX)
//
//   if (i > (int)this->0x28) return 0;                      // `cmp eax,[ecx+0x28] ; jle` : SIGNED compare (a negative i passes)
//   return this->0x2C + (uint32_t)i * 0xBC;             // `imul eax,eax,0xBC ; add eax,edx`, 32-bit wrap
//
// Caller: CSaveInventory::Load / GetHeader (direct calls with ECX = this and one pushed argument).
// Verified in the function lab (tests/lab/FUN_00555890.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00555890(void* self, void* /*edx*/, int32_t i) {
    if (i > h2::rd<int32_t>(self, 0x28)) return 0u;
    return h2::rd<uint32_t>(self, 0x2C) + static_cast<uint32_t>(i) * 0xBCu;
}

} // namespace h2::impl

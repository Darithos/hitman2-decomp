// FUN_005f9b30 -- 0x005F9B30 -- vtable method (data xrefs 0x00661774, 0x00661B9C, 0x00661D1C, 0x00661E94, 0x0066221C): this[0x8031] (an unaligned dword, a base pointer) plus `offset`, or 0.
//
//   uint32_t __thiscall FUN_005f9b30(void* this, uint32_t offset);   // RET 4; EAX = base + offset, or 0 when base == 0 or offset == 0 (all of EAX)
//
//   base = [this + 0x8031];  if (base == 0) return 0;  if (offset == 0) return 0;  return base + offset;
//
// Verified in the function lab (tests/lab/FUN_005f9b30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9b30(void* self, void* /*edx*/, uint32_t offset) {
    const uint32_t base = h2::rd<uint32_t>(self, 0x8031);
    if (base == 0u) return base;
    if (offset == 0u) return 0u;
    return base + offset;
}

} // namespace h2::impl

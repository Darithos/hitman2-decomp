// FUN_005f9cc0 -- 0x005F9CC0 -- [this + 0x8031] (an unaligned dword, a base pointer) plus the dword at obj+4, or 0 when obj is null (caller 0x005ECE27: `push eax ; mov ecx,esi ; call`).
//
//   uint32_t __thiscall FUN_005f9cc0(void* this, void* obj);   // RET 4; EAX = base + [obj+4], or 0 for a null obj (all of EAX)
//
//   if (!obj) return 0;  return [this + 0x8031] + [obj + 4];
//
// Verified in the function lab (tests/lab/FUN_005f9cc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9cc0(void* self, void* /*edx*/, void* obj) {
    if (!obj) return 0u;
    return h2::rd<uint32_t>(self, 0x8031) + h2::rd<uint32_t>(obj, 4);
}

} // namespace h2::impl

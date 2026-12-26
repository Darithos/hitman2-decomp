// FUN_005f95f0 -- 0x005F95F0 -- give entry `idx` back to the handle pool: it becomes the head of the free list.
//
//   uint32_t __thiscall FUN_005f95f0(void* this, uint32_t idx);    // RET 4 (caller 0x005F9667: `push eax ; call`, ECX = pool); EAX = idx (`mov eax,[esp+4]`, all of EAX)
//
//   entry(idx).next = this[1] | 0x80000000;          // [this + idx*8 + 0xC] = old free head, high bit = free
//   this[1] = idx;
//   this[0] -= 1;
//   return idx;
//
// Verified in the function lab (tests/lab/FUN_005f95f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f95f0(void* self, void* /*edx*/, uint32_t idx) {
    const uint32_t head = h2::rd<uint32_t>(self, 4) | 0x80000000u;
    h2::wr<uint32_t>(self, static_cast<uintptr_t>(idx) * 8 + 0xC, head);
    h2::wr<uint32_t>(self, 4, idx);
    h2::wr<uint32_t>(self, 0, h2::rd<uint32_t>(self, 0) - 1u);
    return idx;
}

} // namespace h2::impl

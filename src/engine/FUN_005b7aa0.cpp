// FUN_005b7aa0 -- 0x005B7AA0 -- iozip.cpp: relative lookup in a ring buffer of 1000 dword entries (a history/log ring of the class that stores [this+0xFAF] = current index,
// [this+0xFB3] = relative cursor, the entry table at this+0xF).
//
//   uint32_t __thiscall FUN_005b7aa0(void* this, int32_t delta);      // RET 4; EAX = a full dword on every path (pointer / table entry)
//
//   if (delta == 0) return this + 0x1007;                              // the "current" text buffer
//   cur = [this+0xFB3];
//   if (cur + delta > 1000 || cur + delta < -1000) return 0x006A537C; // address of a .data constant (address-of only, not a global access)
//   i = [this+0xFAF] + cur + delta;
//   if (i < 0)    i += ((-1 - i) / 1000 + 1) * 1000;                  // unsigned divide by 1000 (the original uses the 0x10624DD3 reciprocal)
//   if (i > 999)  i += (-1 - (i - 1000) / 1000) * 1000;
//   return [this + 0xF + i * 4];
//
// Convention from the asm: ECX read first (`lea eax,[ecx+0x1007]`), one stack argument, `ret 4`. Verified in the function lab (tests/lab/FUN_005b7aa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7aa0(void* self, void* /*edx*/, int32_t delta) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (delta == 0) return base + 0x1007u;
    const int32_t cur = h2::rd<int32_t>(self, 0xFB3);
    const int32_t s = cur + delta;
    if (s > 1000) return 0x006A537Cu;
    if (s < -1000) return 0x006A537Cu;
    uint32_t i = h2::rd<uint32_t>(self, 0xFAF) + static_cast<uint32_t>(cur) + static_cast<uint32_t>(delta);
    if (static_cast<int32_t>(i) < 0) {
        const uint32_t q = (0xFFFFFFFFu - i) / 1000u + 1u;
        i += q * 1000u;
    }
    if (static_cast<int32_t>(i) > 999) {
        const uint32_t q = 0xFFFFFFFFu - (i - 1000u) / 1000u;
        i += q * 1000u;
    }
    return h2::rd<uint32_t>(self, static_cast<uint32_t>(0xFu + i * 4u));
}

} // namespace h2::impl

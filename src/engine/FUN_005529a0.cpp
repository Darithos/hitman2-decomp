// FUN_005529a0 -- 0x005529A0 (saveinv.cpp, CSaveInventory family, unnamed) -- setter with a range check: store the argument at this+4 when it is <= 0x4800 (unsigned), else store 0.
//
//   uint32_t __thiscall FUN_005529a0(void* this, uint32_t v);      // RET 4; EAX = v on both paths (`mov eax,[esp+4]` is never overwritten)
//
//   if (v > 0x4800u) this->0x04 = 0; else this->0x04 = v;          // JA = unsigned compare
//   return v;
//
// Caller: FUN_00555620 (0x0055566E), a direct call with ECX = this and one pushed argument.
// Verified in the function lab (tests/lab/FUN_005529a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005529a0(void* self, void* /*edx*/, uint32_t v) {
    h2::wr<uint32_t>(self, 0x04, v > 0x4800u ? 0u : v);
    return v;
}

} // namespace h2::impl

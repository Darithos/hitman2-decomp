// FUN_005e6e30 -- 0x005E6E30 -- read a dword at base + [this].
//
//   uint32_t __thiscall FUN_005e6e30(void* this, const void* base);      // RET 4 (~40 callers in 0x005D86xx-0x005DACxx: `push base ; mov ecx,.. ; call`); EAX = the dword, in full
//
//   return [base + [this]] ;
//
// Verified in the function lab (tests/lab/FUN_005e6e30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6e30(void* self, void* /*edx*/, const void* base) {
    const uint32_t off = h2::rd<uint32_t>(self, 0);
    return h2::rd<uint32_t>(base, off);
}

} // namespace h2::impl

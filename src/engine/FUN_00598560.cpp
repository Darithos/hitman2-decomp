// FUN_00598560 -- 0x00598560 -- CMoveAlongPath sub-struct default values: five float stores.
//
//   uint32_t __thiscall FUN_00598560(void* this);          // plain RET; EAX is NOT written (the caller's EAX returns)
//
//   [this+0x28]=0.5f (0x3F000000) ; [this+0x24]=-1.0f (0xBF800000) ; [this+0x2C]=0.01f (0x3C23D70A) ; [this+0x30]=3.0f (0x40400000) ; [this+0x34]=0.75f (0x3F400000) ; ret
//
// `entryEax` (the hook stub passes the caller's EAX in EDX) is returned because the original never touches EAX.
// Verified in the function lab (tests/lab/FUN_00598560.cpp: entry EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598560(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x28, 0x3F000000u);
    h2::wr<uint32_t>(self, 0x24, 0xBF800000u);
    h2::wr<uint32_t>(self, 0x2c, 0x3C23D70Au);
    h2::wr<uint32_t>(self, 0x30, 0x40400000u);
    h2::wr<uint32_t>(self, 0x34, 0x3F400000u);
    return entryEax;
}

} // namespace h2::impl

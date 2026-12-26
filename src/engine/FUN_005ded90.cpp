// FUN_005ded90 -- 0x005DED90 -- element-count getter of a vector wrapper: `return this->[+4]->[+8]` (callers: FUN_005deda0 x3).
//
//   uint32_t __thiscall FUN_005ded90(void* this);           // plain RET, no stack argument; EAX = the dword at [[this+4]+8] (full write)
//
// Verified in the function lab (tests/lab/FUN_005ded90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ded90(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(h2::rdp(self, 4), 8);
}

} // namespace h2::impl

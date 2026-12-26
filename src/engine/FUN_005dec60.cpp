// FUN_005dec60 -- 0x005DEC60 -- element-count getter of a vector wrapper: `return this->[+4]->[+0x14]` (callers: FUN_005deda0 x3).
//
//   uint32_t __thiscall FUN_005dec60(void* this);           // plain RET, no stack argument; EAX = the dword at [[this+4]+0x14] (full write)
//
// Verified in the function lab (tests/lab/FUN_005dec60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dec60(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(h2::rdp(self, 4), 0x14);
}

} // namespace h2::impl

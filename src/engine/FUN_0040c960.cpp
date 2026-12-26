// FUN_0040c960 -- 0x0040C960 -- getter: returns the dword at this+8 (vtable slot 3 of the 0x0063B888 class and of several derived classes' tables).
//
//   uint32_t __thiscall FUN_0040c960(void* this);        // RET; EAX = this->0x08 (the full dword)
//
// Verified in the function lab (tests/lab/FUN_0040c960.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040c960(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x08);
}

} // namespace h2::impl

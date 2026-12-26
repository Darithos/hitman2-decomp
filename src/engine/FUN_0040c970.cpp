// FUN_0040c970 -- 0x0040C970 -- getter: returns the dword at this+4 (vtable slot 4 of the 0x0063B888 class and of many derived classes' tables; one direct call at 0x005E98C7 is a virtual call).
//
//   uint32_t __thiscall FUN_0040c970(void* this);        // RET; EAX = this->0x04 (the full dword)
//
// Verified in the function lab (tests/lab/FUN_0040c970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040c970(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x04);
}

} // namespace h2::impl

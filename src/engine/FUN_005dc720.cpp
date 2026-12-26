// FUN_005dc720 -- 0x005DC720 -- getter: the dword at this+0x20 (`mov eax,[ecx+0x20] ; ret`).
//
//   uint32_t __thiscall FUN_005dc720(void* this);                   // plain RET, no stack argument; callers 0x005D5AE4, 0x005D5BB3 (both in FUN_005d5a40)
//
//   return [this+0x20] ;                                            // all of EAX
//
// Verified in the function lab (tests/lab/FUN_005dc720.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc720(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x20);
}

} // namespace h2::impl

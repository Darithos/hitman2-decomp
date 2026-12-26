// FUN_005e6e40 -- 0x005E6E40 -- read the dword that the pointer at [this] points to.
//
//   uint32_t __thiscall FUN_005e6e40(void* this);      // plain RET, no stack argument (~25 callers in 0x005D7C98-0x005DB930: `mov ecx,ebp ; call`); EAX = the dword, in full
//
//   return *(uint32_t*)[this] ;
//
// Verified in the function lab (tests/lab/FUN_005e6e40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6e40(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(h2::rdp(self, 0), 0);
}

} // namespace h2::impl

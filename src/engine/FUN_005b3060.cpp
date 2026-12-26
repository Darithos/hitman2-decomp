// FUN_005b3060 -- 0x005B3060 -- getter: the first dword of a small string object (its char* pointer). Called with ECX = the object (FUN_005b3dd0, FUN_00402350, FUN_004034f0 ...).
//
//   uint32_t __thiscall FUN_005b3060(void* this);     // plain RET, no stack argument; EAX = this->[0], all of EAX (`mov eax,[ecx]`)
//
//   return this->[0];
//
// Verified in the function lab (tests/lab/FUN_005b3060.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b3060(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0);
}

} // namespace h2::impl

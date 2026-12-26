// FUN_00565df0 -- 0x00565DF0 -- (boid_if.cpp) increment the dword at this+4 and return this: `mov eax,ecx ; inc dword ptr [eax+4] ; ret`.
//
//   void* __thiscall FUN_00565df0(void* this);        // plain RET, no stack argument; EAX = this (all of EAX)
//
//   [this+4] += 1;  return this;
//
// Verified in the function lab (tests/lab/FUN_00565df0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00565df0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(self, 4) + 1u);
    return self;
}

} // namespace h2::impl

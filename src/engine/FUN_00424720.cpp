// FUN_00424720 -- 0x00424720 -- constructor of the global object at 0x006A8330 (called from FUN_004246F0): clear two fields, return this.
//
//   void* __thiscall FUN_00424720(void* this);     // plain RET, no stack argument; EAX = this (`mov eax,ecx` first, all of EAX)
//
//   this->0x10 = 0 ; this->0x04 = 0 ; return this ;
//
// Verified in the function lab (tests/lab/FUN_00424720.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00424720(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    return self;
}

} // namespace h2::impl

// ZItemContainer vtable slot 197 -- 0x004799E0 -- clear flag bit 6 (0x40) at +0x08, then pass this->vf9() to 0x00479820.
//
//   uint32_t __thiscall ZItemContainer_vf197(ZItemContainer* this, uint32_t arg1 /*unused*/);   // RET 4; EAX = (result of 0x00479820 with its low byte forced to 1)
//
//   this->dword[+0x08] &= 0xFFFFFFBF;
//   r9 = this->vf9();                  // vtable slot 0x24/4 = 9, no args, vtable pointer loaded before the store above
//   r  = 0x00479820(this, r9);         // thiscall, 1 stack arg
//   return (r & 0xFFFFFF00) | 1;       // the original ends in `mov al,1`: bits 8..31 of EAX are what the 0x00479820 call left there
//
// EAX: only AL is written by the original (`MOV AL,1`); the upper 24 bits come from the 0x00479820 result and are reproduced exactly.
// The stack argument is not read by the original.
// Verified in the function lab (tests/lab/ZItemContainer_vf197.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemContainer_vf197(void* self, void* /*edx*/, uint32_t /*arg1*/) {
    wr<uint32_t>(self, 0x08, rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    const uint32_t r9 = h2::vcall<uint32_t>(self, 0x24 / 4);
    const uint32_t r = h2::callThis<uint32_t>(0x00479820, self, r9);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// FUN_00484ba0 -- 0x00484BA0 -- store the argument at this+8 and return it: `mov eax,[esp+4] ; mov [ecx+8],eax ; ret 4`.
//
//   uint32_t __thiscall FUN_00484ba0(void* this, uint32_t a);       // RET 4 (callers 0x00481033 ActionPickupItem, 0x004809D0 AddAction: `call`); EAX = a (all of EAX)
//
//   [this+8] = a ; return a ;
//
// Verified in the function lab (tests/lab/FUN_00484ba0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00484ba0(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 8, a);
    return a;
}

} // namespace h2::impl

// CHM2Button vtable slot 83 -- 0x00534390 -- run the base ZCONTROL routine 0x004BF300, then set the field at +0x74 to 0xAB.
//
//   uint32_t __thiscall CHM2Button_vf083(CHM2Button* this);     // plain RET; EAX = the result of the 0x004BF300 call (the store does not touch EAX)
//
// 1. r = callThis(0x004BF300, this)           (no stack arguments, plain RET; its EAX is the result of its last virtual call, after `mov eax,[esi+0x70]`)
// 2. *(uint32_t*)(this + 0x74) = 0xAB         (AFTER the call: it overwrites whatever the callee stored there, e.g. its `or [esi+0x74],ecx` and `mov [esi+0x70],0`)
// 3. return r
// Verified in the function lab (tests/lab/CHM2Button_vf083.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Button_vf083(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x004BF300, self);
    wr<uint32_t>(self, 0x74, 0xABu);
    return r;
}

} // namespace h2::impl

// CHM2Button vtable slot 82 -- 0x00534370 -- run the base ZBUTTON routine 0x004BEB40, then set the field at +0x74 to 0xAB.
//
//   uint32_t __thiscall CHM2Button_vf082(CHM2Button* this);     // plain RET; EAX = the result of the 0x004BEB40 call (the store does not touch EAX)
//
// 1. r = callThis(0x004BEB40, this)           (no stack arguments, plain RET; ends in `jmp 0x004BF0B0`, so its EAX is the result of that function's last call)
// 2. *(uint32_t*)(this + 0x74) = 0xAB         (AFTER the call: it overwrites whatever the callee stored there)
// 3. return r
// 0x004BEB40 loads EAX first thing (mov eax,[0x6A8C64]) and ends in 0x004BF0B0 (last call result), so its EAX never depends on the caller's EAX.
// Verified in the function lab (tests/lab/CHM2Button_vf082.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Button_vf082(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x004BEB40, self);
    wr<uint32_t>(self, 0x74, 0xABu);
    return r;
}

} // namespace h2::impl

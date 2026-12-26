// CHM2Button_vf214 -- 0x00534480 -- returns this - 0xE9 (lea eax,[ecx-0xE9]); `this` is never dereferenced (adjusts to an embedded base subobject).
//
//   uint32_t __thiscall CHM2Button_vf214(void* this);   // RET
//
// EAX at the ret: EAX = this + (-0xE9).
// Verified in the function lab (tests/lab/CHM2Button_vf214.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CHM2Button_vf214(void* self, void* /*edx*/) {
    return (uint32_t)((uintptr_t)self - 0xE9);
}

} // namespace h2::impl

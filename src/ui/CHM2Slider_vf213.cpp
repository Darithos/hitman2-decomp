// CHM2Slider_vf213 -- 0x00534490 -- returns the unaligned dword at this+0xF9.
//
//   uint32_t __thiscall CHM2Slider_vf213(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/CHM2Slider_vf213.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CHM2Slider_vf213(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0xF9);
}

} // namespace h2::impl

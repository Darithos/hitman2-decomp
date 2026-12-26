// FUN_00598060 -- 0x00598060 -- CMoveAlongPath helper: copy the first and the third dword of the source (a 12-byte vector without its middle dword) into this.
//
//   uint32_t __thiscall FUN_00598060(void* this, const void* src);   // RET 4; EAX = the loaded dword src[2] (src+8)
//
//   mov eax,[esp+4] ; mov edx,[eax] ; mov [ecx],edx ; mov eax,[eax+8] ; mov [ecx+8],eax ; ret 4
//
// Access order kept (read src+0, write this+0, read src+8, write this+8): src may overlap this.
// Verified in the function lab (tests/lab/FUN_00598060.cpp, including overlapping source/destination). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598060(void* self, void* /*edx*/, void* src) {
    const uint32_t v0 = h2::rd<uint32_t>(src, 0);
    h2::wr<uint32_t>(self, 0, v0);
    const uint32_t v2 = h2::rd<uint32_t>(src, 8);
    h2::wr<uint32_t>(self, 8, v2);
    return v2;
}

} // namespace h2::impl

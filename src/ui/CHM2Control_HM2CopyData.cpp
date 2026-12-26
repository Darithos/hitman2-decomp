// CHM2Control_HM2CopyData -- 0x00533D10 (gfxhandler_hitman2.cpp; direct callers CopyData at 0x0053435E / 0x0053451E) -- copy the two data dwords this+4 and this+8 from another control.
//
//   uint32_t __thiscall CHM2Control_HM2CopyData(void* this, const void* src);    // RET 4; EAX = the value copied last (src+8)
//
//   dword[this + 4] = dword[src + 4];       // `mov edx,[eax+4] ; mov [ecx+4],edx`
//   dword[this + 8] = dword[src + 8];       // `mov eax,[eax+8] ; mov [ecx+8],eax`  -> EAX = the second value, all of EAX
//   return the second value;
//
// The reads and writes keep the original's order (read +4, write +4, read +8, write +8): an overlapping src (src = this - 4) makes the second read see the first write.
// PS2 twin: this+4 = src+4; this+8 = src+8 (void; the PC version leaves the last value in EAX, which callers may read).
// Verified in the function lab (tests/lab/CHM2Control_HM2CopyData.cpp, including the overlapping case). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CHM2Control_HM2CopyData(void* self, void* /*edx*/, const void* src) {
    const uint32_t a = h2::rd<uint32_t>(src, 4);
    h2::wr<uint32_t>(self, 4, a);
    const uint32_t b = h2::rd<uint32_t>(src, 8);
    h2::wr<uint32_t>(self, 8, b);
    return b;
}

} // namespace h2::impl

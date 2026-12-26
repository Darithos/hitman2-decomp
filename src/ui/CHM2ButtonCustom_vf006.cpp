// CHM2ButtonCustom vtable slot 6 -- 0x00534810 -- read the object from a stream: the CHM2Button part (0x005343E0); only if that reports success (AL != 0), also the
// five dwords this+0xC4 .. this+0xD7 as one raw block of 0x14 bytes.
//
//   uint32_t __thiscall CHM2ButtonCustom_vf006(CHM2ButtonCustom* this, ZLoadGame* stream);     // RET 4
//
// r = callThis(0x005343E0, this, stream)                           (CHM2Button_vf006, RET 4)
// if (AL(r) == 0) return r;                                        (only AL is tested; the original leaves the full EAX of the callee)
// r2 = stream.vf6(this + 0xC4, 0x14)                               (virtual slot 0x18/4 = 6: read raw bytes into (pointer, byte count); the vtable pointer is read after step 1)
// return (r2 & 0xFFFFFF00) | 1;                                    // `mov al,1` sets only AL: bits 8..31 are those of the virtual call's EAX
// 0x005343E0 writes EAX (its callee chain 0x004BF1F0 -> 0x0043F130 -> 0x0043BC30 starts with an `lea eax`) before it can leave the caller's, and the stream's raw-read method (ZLoadGame
// slot 6, 0x0042BA80) writes EAX on every path, so neither result depends on the EAX at the call (no entryEax needed).
// Verified in the function lab (tests/lab/CHM2ButtonCustom_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2ButtonCustom_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x005343E0, self, stream);
    if ((r & 0xFFu) == 0) return r;
    const uint32_t r2 = h2::vcall<uint32_t>(stream, 6, static_cast<const void*>(static_cast<uint8_t*>(self) + 0xC4), 0x14u);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

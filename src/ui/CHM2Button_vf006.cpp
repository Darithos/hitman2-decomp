// CHM2Button vtable slot 6 -- 0x005343E0 -- read the object from a stream: the ZCONTROL part (0x004BF1F0); only if that reports success (AL != 0), also the +0xB4 part.
//
//   uint32_t __thiscall CHM2Button_vf006(CHM2Button* this, void* stream);     // RET 4
//
// r = callThis(0x004BF1F0, this, stream)                           (ZCONTROL_vf006, RET 4)
// if (AL(r) == 0) return r;                                        (only AL is tested; the original leaves the full EAX of the callee)
// return callThis(0x00533D60, this + 0xB4, stream)                 (RET 4; EAX = its result, upper 24 bits as the callee leaves them)
// The callees load EAX before they can leave the caller's, so the results never depend on the EAX at the call (no entryEax needed).
// Verified in the function lab (tests/lab/CHM2Button_vf006.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Button_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004BF1F0, self, stream);
    if ((r & 0xFFu) == 0) return r;
    return h2::callThis<uint32_t>(0x00533D60, static_cast<uint8_t*>(self) + 0xB4, stream);
}

} // namespace h2::impl

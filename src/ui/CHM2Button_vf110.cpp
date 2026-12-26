// CHM2Button vtable slot 110 -- 0x00534310 -- serialise: the ZBUTTON part first (0x004BEA70), then the CHM2Button part (this + 0xB4) into the same stream.
//
//   uint32_t __thiscall CHM2Button_vf110(CHM2Button* this, void* stream);     // RET 4; EAX = the result of the 0x00533CD0 call (last call before the RET)
//
// 1. callThis(0x004BEA70, this, stream)             (ZBUTTON_vf110, RET 4; its result is ignored: EAX is overwritten by step 2's callee)
// 2. return callThis(0x00533CD0, this + 0xB4, stream)   (RET 4)
// 0x00533CD0 ends in `call 0x005BF900`; every path of the callee chain sets EAX (movzx eax,al in 0x005C0460) before it can be left over, so the result does
// not depend on the caller's EAX at the call (no entryEax needed). Verified in the function lab (tests/lab/CHM2Button_vf110.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Button_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004BEA70, self, stream);
    return h2::callThis<uint32_t>(0x00533CD0, static_cast<uint8_t*>(self) + 0xB4, stream);
}

} // namespace h2::impl

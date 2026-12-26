// CHM2Slider vtable slot 110 -- 0x005344D0 -- stream load: run the base-class load, then load the slider's own member block at this+0xE9 from the same stream.
//
//   uint32_t __thiscall CHM2Slider_vf110(CHM2Slider* this, ZStream* stream);     // RET 4; EAX = the result of the LAST call (0x00533CD0), see below
//
// callThis(0x004C3040, this, stream);                                            // base load (__thiscall, 1 stack arg, RET 4); result ignored
// return callThis(0x00533CD0, this + 0xE9, stream);                              // member-block load (__thiscall, 1 stack arg, RET 4); its result stays in EAX
//
// EAX AT THE RET is the result of 0x00533CD0 as that function leaves it (its last act is a call to 0x005BF900 that may keep the upper EAX bits of its entry value). That is
// reproduced by simply passing the result through: 0x00533CD0 overwrites EAX unconditionally (`lea eax,[esi+4]`) before anything can depend on the caller's EAX, so no EAX
// preloading is needed before the call.
// Verified in the function lab (tests/lab/CHM2Slider_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Slider_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004C3040, self, stream);
    return h2::callThis<uint32_t>(0x00533CD0, static_cast<uint8_t*>(self) + 0xE9, stream);
}

} // namespace h2::impl

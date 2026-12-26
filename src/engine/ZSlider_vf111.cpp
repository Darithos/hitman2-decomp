// ZSlider vtable slot 111 -- 0x004C30E0 -- copy: run the ZCONTROL base copy, then copy the slider's own dword at +0xAC from the source object.
//
//   uint32_t __thiscall ZSlider_vf111(ZSlider* this, ZSlider* src);                 // RET 4; EAX = the value copied (src->0xAC), NOT void
//
// callThis(0x004BF080, this, src);          // ZCONTROL_vf111 (__thiscall, 1 stack arg, RET 4); its result is overwritten
// v = src->0xAC  (read AFTER the call);  this->0xAC = v;  return v;               // the original leaves `mov eax,[edi+0xac]` in EAX
//
// Verified in the function lab (tests/lab/ZSlider_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x004BF080, self, src);
    const uint32_t v = rd<uint32_t>(src, 0xAC);
    wr<uint32_t>(self, 0xAC, v);
    return v;
}

} // namespace h2::impl

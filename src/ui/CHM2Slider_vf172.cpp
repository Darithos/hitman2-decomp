// CHM2Slider vtable slot 172 -- 0x005345D0 -- forward a three-argument call to the base class and then to the member block at +0xE9.
//
//   uint32_t __thiscall CHM2Slider_vf172(CHM2Slider* this, uint32_t a0, uint32_t a1, uint32_t a2);   // RET 0xC; EAX = the result of the LAST call (0x005340A0)
//
// callThis(0x004B91E0, this, a0, a1, a2);                                        // base handler (__thiscall, 3 stack args, RET 0xC); result ignored
// return callThis(0x005340A0, this + 0xE9, a0, a1, a2);                          // member-block handler (__thiscall, 3 stack args, RET 0xC); its result stays in EAX
//
// The original pushes edi, ebx, ebp = a2, a1, a0 (a0 is the first C argument) for both calls and re-uses the same three register copies. 0x005340A0 starts with
// `mov eax,[esi]`, so its result does not depend on the caller's EAX: no EAX preloading is needed.
// Verified in the function lab (tests/lab/CHM2Slider_vf172.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Slider_vf172(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x004B91E0, self, a0, a1, a2);
    return h2::callThis<uint32_t>(0x005340A0, static_cast<uint8_t*>(self) + 0xE9, a0, a1, a2);
}

} // namespace h2::impl

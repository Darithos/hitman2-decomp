// CHM2Slider vtable slot 111 -- 0x005344F0 -- copy from another object: run the base-class copy, and if the source is a slider (class id 0x0010042C) copy the member block at +0xE9.
//
//   uint32_t __thiscall CHM2Slider_vf111(CHM2Slider* this, CHM2Slider* src);     // RET 4; EAX depends on the path, see below
//
// callThis(0x004C30E0, this, src);                                               // base copy (__thiscall, 1 stack arg, RET 4); result ignored
// r = src.vf115(0x0010042C);                                                     // vtable slot 115 (0x1CC / 4) of src, 1 stack arg ("is of class"); only AL is tested
// if (AL(r) == 0) return r;                                                      // EAX = the full vf115 result
// return callThis(0x00533D10, this + 0xE9, src + 0xE9);                          // member-block copy (__thiscall, 1 stack arg, RET 4); EAX = its result
//
// EAX at the RET: the vf115 result on the early path (its upper 24 bits are returned as the callee left them), the 0x00533D10 result otherwise. Both callees overwrite EAX
// before anything can depend on the caller's EAX (vf115 slot of the slider = 0x0043E880 starts with `mov eax,[ecx+0xC]`; 0x00533D10 starts with `mov eax,[esp+4]`), so no
// EAX preloading is needed.
// Verified in the function lab (tests/lab/CHM2Slider_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Slider_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x004C30E0, self, src);
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x0010042Cu);
    if ((r & 0xFFu) == 0u) return r;
    return h2::callThis<uint32_t>(0x00533D10, static_cast<uint8_t*>(self) + 0xE9, static_cast<uint8_t*>(src) + 0xE9);
}

} // namespace h2::impl

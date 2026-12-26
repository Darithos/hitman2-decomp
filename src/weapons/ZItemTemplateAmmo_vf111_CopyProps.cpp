// ZItemTemplateAmmo vtable slot 111 (CopyProps) -- 0x00478720 -- copy the template properties from another template; when it is also a ZItemTemplateAmmo
// (type id 0x1007D5) copy the seven property dwords +0x7C .. +0x94.
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf111_CopyProps(ZItemTemplateAmmo* this, ZItemTemplateAmmo* src);   // RET 4; see EAX below
//
// 0x0043F960(this, src)                             (__thiscall, 1 stack arg, the base copy: tail-jumps on, callee pops; result ignored)
// r = src.vf115(0x1007D5);                          (virtual slot 0x1CC/4; only AL is tested)
// if (AL(r) == 0) return r;                         // EAX = the full virtual-call result
// copy +0x7C, +0x80, +0x84, +0x88, +0x8C, +0x90, +0x94 from src to this, each one read from src right before it is written (so an overlapping src behaves as
// in the original);  return src->0x90 as read;      // the last `mov eax,[esi+..]` of the copy is the +0x90 one (the others go through ECX/EDX)
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf111_CopyProps.cpp), full EAX compared on both paths, also with src overlapping this.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateAmmo_vf111_CopyProps(void* self, void* /*edx*/, void* src) {
    h2::callThis<void>(0x0043F960, self, src);
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x001007D5u);
    if ((r & 0xFFu) == 0u) return r;
    wr<uint32_t>(self, 0x7C, rd<uint32_t>(src, 0x7C));
    wr<uint32_t>(self, 0x80, rd<uint32_t>(src, 0x80));
    wr<uint32_t>(self, 0x84, rd<uint32_t>(src, 0x84));
    wr<uint32_t>(self, 0x88, rd<uint32_t>(src, 0x88));
    wr<uint32_t>(self, 0x8C, rd<uint32_t>(src, 0x8C));
    const uint32_t v90 = rd<uint32_t>(src, 0x90);
    wr<uint32_t>(self, 0x90, v90);
    wr<uint32_t>(self, 0x94, rd<uint32_t>(src, 0x94));
    return v90;
}

} // namespace h2::impl

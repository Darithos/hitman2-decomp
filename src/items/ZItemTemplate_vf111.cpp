// ZItemTemplate vtable slot 111 -- 0x00472C80 -- base-class part, then (if obj->vf115(0x1007D3) says yes) copy six dwords from obj.
//
//   uint32_t __thiscall ZItemTemplate_vf111(ZItemTemplate* this, ZGEOM* obj);      // RET 4
//
// 1. 0x0043F960 (thiscall, ECX = this) with (obj)                                    (result ignored)
// 2. r = obj->vf115(0x1007D3)   (virtual slot 115 = +0x1CC; vtable pointer read AFTER step 1); only AL of r is tested
// 3. if AL(r) != 0:  this->{0x5C,0x60,0x64,0x68,0x6C,0x78} = obj->{0x5C,0x60,0x64,0x68,0x6C,0x78}   (each dword read then written, in that order)
// EAX at the RET (the original is not void): AL(r) == 0 -> r (all 32 bits); otherwise the last loaded dword, obj->0x78.
//
// Verified in the function lab (tests/lab/ZItemTemplate_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplate_vf111(void* self, void* /*edx*/, void* obj) {
    h2::callThis<uint32_t>(0x0043F960, self, obj);
    const uint32_t r = h2::vcall<uint32_t>(obj, 115, 0x001007D3u);
    if ((r & 0xFFu) == 0) return r;
    wr<uint32_t>(self, 0x5C, rd<uint32_t>(obj, 0x5C));
    wr<uint32_t>(self, 0x60, rd<uint32_t>(obj, 0x60));
    wr<uint32_t>(self, 0x64, rd<uint32_t>(obj, 0x64));
    wr<uint32_t>(self, 0x68, rd<uint32_t>(obj, 0x68));
    wr<uint32_t>(self, 0x6C, rd<uint32_t>(obj, 0x6C));
    const uint32_t last = rd<uint32_t>(obj, 0x78);
    wr<uint32_t>(self, 0x78, last);
    return last;
}

} // namespace h2::impl

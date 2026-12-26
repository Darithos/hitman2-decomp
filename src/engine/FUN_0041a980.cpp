// FUN_0041a980 -- 0x0041A980 -- sysmemps2new.cpp: allocate/initialise a 16-byte record header in front of a payload: obtain a record through one of two allocators, fill its header, return the payload pointer.
//
//   uint32_t __thiscall FUN_0041a980(void* this, uint32_t tag);   // RET 4; EAX = r + 0x10 in full (r = the allocator result)
//
//   if (byte[this+0x30] == 0) r = 0x005A0D7B(tag + 0x10);                         // __cdecl, one stack arg (RET, caller `add esp,4`)
//   else { r = 0x005B9C80([this+0x31] as ECX, tag + 0x10);  tag |= 0x40000000; }   // thiscall, one stack arg (RET 4)
//   [r+8] = tag;  [r+4] = 1;  [r+0xC] = 0;  return r + 0x10;
//
// Verified in the function lab (tests/lab/FUN_0041a980.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041a980(void* self, void* /*edx*/, uint32_t tag) {
    uint32_t r;
    if (h2::rd<uint8_t>(self, 0x30) == 0) {
        r = h2::callCdecl<uint32_t>(0x005A0D7B, tag + 0x10u);
    } else {
        r = h2::callThis<uint32_t>(0x005B9C80, h2::rdp(self, 0x31), tag + 0x10u);
        tag |= 0x40000000u;
    }
    h2::wr<uint32_t>(reinterpret_cast<void*>(r), 0x8, tag);
    h2::wr<uint32_t>(reinterpret_cast<void*>(r), 0x4, 1u);
    h2::wr<uint32_t>(reinterpret_cast<void*>(r), 0xC, 0u);
    return r + 0x10u;
}

} // namespace h2::impl

// ZHITMAN2 vtable slot 264 -- 0x00511B50 -- true when bit 1 of the dword at +0xB69 or bit 10 of the dword at +0x440 is set.
//
//   bool __thiscall ZHITMAN2_vf264(ZHITMAN2* this);                          // RET, bool in AL (upper EAX bits are the old +0x440 bits)
//
// Verified in the function lab (tests/lab/ZHITMAN2_vf264.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZHITMAN2_vf264(void* self, void* /*edx*/) {
    return ((rd<uint32_t>(self, 0xB69) & 0x2) | (rd<uint32_t>(self, 0x440) & 0x400)) != 0;
}

} // namespace h2::impl

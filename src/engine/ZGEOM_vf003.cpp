// ZGEOM vtable slot 3 -- 0x0043B920 -- bit 5 of the flag dword at +0x14.
//
//   bool __thiscall ZGEOM_vf003(ZGEOM* this);                                // RET, bool in AL (the original leaves (flags >> 13) in EAX bits 8..)
//
// Verified in the function lab (tests/lab/ZGEOM_vf003.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZGEOM_vf003(void* self, void* /*edx*/) {
    return ((rd<uint32_t>(self, 0x14) >> 5) & 1) != 0;
}

} // namespace h2::impl

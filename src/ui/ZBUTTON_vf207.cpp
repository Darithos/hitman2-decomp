// ZBUTTON vtable slot 207 -- 0x004BEC00 -- bit 4 of the flag dword at +0x70.
//
//   bool __thiscall ZBUTTON_vf207(ZBUTTON* this);                            // RET, bool in AL (upper EAX bits are (flags >> 5))
//
// Verified in the function lab (tests/lab/ZBUTTON_vf207.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZBUTTON_vf207(void* self, void* /*edx*/) {
    return ((rd<uint32_t>(self, 0x70) >> 4) & 1) != 0;
}

} // namespace h2::impl

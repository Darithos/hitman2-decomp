// ZPlayer_vf356 -- 0x0045B7D0 -- getter: return the address of the embedded sub-object at this+0x5A1.
//
//   void* __thiscall ZPlayer_vf356(void* this);                          // RET; EAX = this + 0x5A1
//
// EAX at the RET: lea eax,[ecx+0x5A1]  -> all 32 bits = this+0x5A1.
// Verified in the function lab (tests/lab/ZPlayer_vf356.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf356(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x5A1u;
}

} // namespace h2::impl

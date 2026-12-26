// ZLNKWHANDS_vf306 -- 0x0045B770 -- getter: return the address of the embedded sub-object at this+0x374.
//
//   void* __thiscall ZLNKWHANDS_vf306(void* this);                          // RET; EAX = this + 0x374
//
// EAX at the RET: lea eax,[ecx+0x374]  -> all 32 bits = this+0x374.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf306.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf306(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x374u;
}

} // namespace h2::impl

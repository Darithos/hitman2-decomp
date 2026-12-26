// ZLNKWHANDS_vf307 -- 0x0045B780 -- getter: return the address of the embedded sub-object at this+0x30C.
//
//   void* __thiscall ZLNKWHANDS_vf307(void* this);                          // RET; EAX = this + 0x30C
//
// EAX at the RET: lea eax,[ecx+0x30C]  -> all 32 bits = this+0x30C.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf307.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf307(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x30Cu;
}

} // namespace h2::impl

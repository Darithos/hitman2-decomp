// ZBaseGeom::GetSize -- 0x005BCC30 -- copy the size triple (this+0x40, three raw dwords) to the caller's buffer.
//
//   void* __thiscall ZBaseGeom::GetSize(ZBaseGeom* this, void* out);   // RET 4; EAX = out (`mov eax,[esp+4]`, never overwritten: all of EAX)
//
//   out[0] = this[0x40]; out[1] = this[0x44]; out[2] = this[0x48];     // raw dword moves (no FPU), read and written alternately as the original does
//
// Verified as a thiscall in the callers (0x004E1532, 0x0043AC70, ...: `push out; mov ecx,obj; call`). The loads and stores stay interleaved so a buffer overlapping the object
// behaves as in the original (the lab drives overlapping buffers).
// Verified in the function lab (tests/lab/ZBaseGeom_GetSize.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZBaseGeom_GetSize(void* self, void* /*edx*/, void* out) {
    h2::wr<uint32_t>(out, 0x0, h2::rd<uint32_t>(self, 0x40));
    h2::wr<uint32_t>(out, 0x4, h2::rd<uint32_t>(self, 0x44));
    h2::wr<uint32_t>(out, 0x8, h2::rd<uint32_t>(self, 0x48));
    return out;
}

} // namespace h2::impl

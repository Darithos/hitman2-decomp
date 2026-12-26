// ZBaseGeom::GetPos -- 0x005BCC70 -- copy the position triple (this+0x24, three raw dwords) to the caller's buffer.
//
//   void* __thiscall ZBaseGeom::GetPos(ZBaseGeom* this, void* out);    // RET 4; EAX = out (`mov eax,[esp+4]`, never overwritten: all of EAX)
//
//   out[0] = this[0x24]; out[1] = this[0x28]; out[2] = this[0x2C];     // raw dword moves (no FPU), read and written alternately as the original does
//
// Verified as a thiscall in the callers (0x0049169B, 0x004F80D4, ...: `push out; mov ecx,obj; call`). The loads and stores stay interleaved (read this+0x24, write out+0,
// read this+0x28, ...) so a buffer overlapping the object behaves as in the original (the lab drives overlapping buffers).
// Verified in the function lab (tests/lab/ZBaseGeom_GetPos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZBaseGeom_GetPos(void* self, void* /*edx*/, void* out) {
    h2::wr<uint32_t>(out, 0x0, h2::rd<uint32_t>(self, 0x24));
    h2::wr<uint32_t>(out, 0x4, h2::rd<uint32_t>(self, 0x28));
    h2::wr<uint32_t>(out, 0x8, h2::rd<uint32_t>(self, 0x2C));
    return out;
}

} // namespace h2::impl

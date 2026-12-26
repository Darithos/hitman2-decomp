// ZFollowGeom::Save -- 0x0049BC40 -- clear flag 0x40 in this+8, then write the 0x0C bytes at this+0x76 to the stream.
//
//   uint32_t __thiscall ZFollowGeom_Save(ZFollowGeom* this, DBWRITE* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1
//
//   [this+8] &= ~0x40 ;
//   r = 0x0042BE80(stream, this+0x76);   // thiscall: ECX = stream (`mov ecx,[esp+8]` after the `push ecx` = the first argument), one stack argument = this+0x76 (RET 4)
//   return (r & 0xFFFFFF00) | 1;          // `mov al,1` writes only AL; 0x0042BE80 returns its receiver in all of EAX (`mov eax,esi`), so bits 8..31 = the stream pointer's
// Callee-EAX: 0x0042BE80 writes all of EAX on its only path (`mov eax,esi ; pop esi ; ret 4`).
// Only a vtable reference (no direct caller). Verified in the function lab (tests/lab/ZFollowGeom_Save.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZFollowGeom_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x76u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

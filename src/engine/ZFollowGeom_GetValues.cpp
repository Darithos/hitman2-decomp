// ZFollowGeom::GetValues -- 0x0049BBF0 -- read one dword from the stream into this+0x72.
//
//   uint32_t __thiscall ZFollowGeom_GetValues(ZFollowGeom* this, DBREAD* stream);   // RET 4 (callers 0x0049BAE8 / 0x0049BC24: `push stream ; call`, ECX = this); EAX = (r & 0xFFFFFF00) | 1
//
//   r = 0x005C1430(stream);        // thiscall (ECX = stream, no stack argument, plain RET); returns the value in all of EAX (every `ret` of it follows `mov eax,edx`)
//   [this+0x72] = r;
//   return (r & 0xFFFFFF00) | 1;   // `mov al,1` writes only AL: bits 8..31 stay the callee's result (so NOT a bool/1)
// Callee-EAX: 0x005C1430 writes all of EAX on every path (read in its asm), so a plain call is faithful. Callers ignore EAX (0x0049BAE8, 0x0049BC24) but it is reproduced anyway.
// Verified in the function lab (tests/lab/ZFollowGeom_GetValues.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZFollowGeom_GetValues(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, stream);
    h2::wr<uint32_t>(self, 0x72, r);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

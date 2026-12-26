// FUN_005984b0 -- 0x005984B0 -- movealongpath.cpp: load 14 consecutive dwords (this+0 .. this+0x34) from a load stream (counterpart of FUN_00598400, which saves them).
//
//   uint32_t __thiscall FUN_005984b0(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last stream call (`mov al,1` writes only AL)
//
//   for (i = 0; i < 14; ++i) 0x0042BDE0(stream, this + 4*i);     // ZLoadGame::operator>>(int*): __thiscall, 1 stack argument (a POINTER; the callee writes 4 bytes there), RET 4;
//                                                                //   the callee returns the stream (ESI) in EAX on every path (read: `mov eax,esi ; pop esi ; ret 4`)
//   return true;
//
// The original is unrolled (14 `push <this+off> ; mov ecx,edi ; call 0x0042BDE0` triples, the stream kept in EDI); the loop is the same sequence of calls in the same order.
// Callee-EAX: 0x0042BDE0 writes all of EAX on its only path (EAX = ECX), so a plain call result is returned. Calling convention: ECX is read first (this), one stack argument, RET 4.
// Verified in the function lab (tests/lab/FUN_005984b0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005984b0(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint32_t r = 0;
    for (uint32_t off = 0; off < 0x38u; off += 4u)
        r = h2::callThis<uint32_t>(0x0042BDE0, stream, base + off);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

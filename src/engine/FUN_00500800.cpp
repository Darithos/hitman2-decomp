// FUN_00500800 -- 0x00500800 -- Save-style method (data reference 0x00656360): clear bit 6 of the flags dword at this+0x08 and write the two dwords at this+0x72 and this+0x76 to the stream argument.
//
//   uint32_t __thiscall FUN_00500800(void* this, void* stream);   // RET 4; EAX = (r2 & 0xFFFFFF00) | 1, r2 = the result of the second stream call
//
//   flags = this->0x08; v1 = this->0x72;  this->0x08 = flags & 0xFFFFFFBF;      // both loaded before the first call, the flags store comes before it too
//   stream.0x0042BDC0(v1);                                                       // __thiscall on the STREAM (ECX = stream), 1 stack argument (RET 4)
//   r2 = stream.0x0042BDC0(this->0x76 /*dword, unaligned, read AFTER the first call*/);
//   return (r2 & 0xFFFFFF00) | 1;                                                // `mov al,1`: bits 8..31 of the last callee's EAX stay
//
// Callee-EAX: 0x0042BDC0 (23 bytes) ends `mov eax,esi ; pop esi ; ret 4` with ESI = ECX = the stream: EAX is written in full on its only path (= the stream pointer), no preload needed.
// No direct caller (vtable slot only): the convention comes from the asm (`mov edi,[esp+0xc]` after two pushes = the stream, `mov esi,ecx`, `ret 4`).
// Verified in the function lab (tests/lab/FUN_00500800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00500800(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    const uint32_t v1 = h2::rd<uint32_t>(self, 0x72);
    h2::wr<uint32_t>(self, 0x8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, v1);
    const uint32_t v2 = h2::rd<uint32_t>(self, 0x76);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, v2);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// FUN_004ff520 -- 0x004FF520 -- Save-style method (data references 0x0064BEC8 .. 0x00655EF8, direct callers inside Save 0x004944B9 / 0x00495309 and FUN_00495CC0 / FUN_00495EE0; the code is shared by several
// classes): clear bit 6 of the flags dword at this+8 and write the dword at this+0x72 to the stream argument.
//
//   uint32_t __thiscall FUN_004ff520(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the stream call
//
//   this->0x08 &= 0xFFFFFFBF;                                      // `mov edx,[ecx+8] ; and edx,0xffffffbf ; mov [ecx+8],edx`
//   r = stream.0x0042BDC0(this->0x72 /*dword, unaligned, read BEFORE the flags store*/);   // __thiscall on the STREAM (ECX = stream), 1 stack argument (RET 4)
//   return (r & 0xFFFFFF00) | 1;                                   // `mov al,1`: bits 8..31 of the callee's EAX stay
//
// Callee-EAX: 0x0042BDC0 (23 bytes) ends `mov eax,esi ; pop esi ; ret 4` with ESI = ECX = the stream: EAX is written in full on its only path (= the stream pointer), no preload needed.
// The convention was confirmed from the callers (`push stream ; mov ecx,this ; call 0x004FF520` style, thiscall) and from the asm (`mov ecx,[esp+4]` = the stream, `ret 4`).
// Verified in the function lab (tests/lab/FUN_004ff520.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004ff520(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu;
    const uint32_t v = h2::rd<uint32_t>(self, 0x72);
    h2::wr<uint32_t>(self, 0x8, flags);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

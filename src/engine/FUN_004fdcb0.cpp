// FUN_004fdcb0 -- 0x004FDCB0 -- vtable method (data reference 0x00655CF0): a Save-style method. Clear bit 6 of the flags dword at this+8, then write the
// two bytes at this+0x88 / this+0x89 and the dword at this+0x76 to the stream argument.
//
//   uint32_t __thiscall FUN_004fdcb0(void* this, void* stream);   // RET 4; EAX = (r3 & 0xFFFFFF00) | 1, r3 = the result of the last stream call
//
//   this->0x08 &= 0xFFFFFFBF;                                        // `and dword ptr [esi+8],0xffffffbf`
//   stream.0x0042BE00(this->0x88 /*byte, zero-extended*/);           // __thiscall on the STREAM (ECX = stream), 1 stack argument (RET 4); reads one byte through the stream's vtable
//   stream.0x0042BE00(this->0x89 /*byte, zero-extended, re-read*/);
//   r3 = stream.0x0042BDC0(this->0x76 /*dword, unaligned, re-read*/);// ECX = stream, 1 stack argument (RET 4)
//   return (r3 & 0xFFFFFF00) | 1;                                    // `mov al,1`: bits 8..31 of the last callee's EAX stay
//
// Callee-EAX: 0x0042BE00 / 0x0042BDC0 / 0x0042BDE0 (the stream write helpers, 23 bytes each) all end `mov eax,esi ; pop esi ; ret 4` with ESI = ECX = the stream: EAX is written in full
// on their only path (= the stream pointer), so a plain call is right and no preload is needed.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `mov edi,[esp+0xc]` = the stream, `ret 4`).
// Verified in the function lab (tests/lab/FUN_004fdcb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004fdcb0(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x88)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x89)));
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x76));
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

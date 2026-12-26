// FUN_00500830 -- 0x00500830 -- Load-style method (data reference 0x00656364): clear bit 6 of the flags dword at this+0x08 and read the two dword members at this+0x72 and this+0x76 from the stream
// argument (the stream gets the ADDRESS of each member).
//
//   uint32_t __thiscall FUN_00500830(void* this, void* stream);   // RET 4; EAX = (r2 & 0xFFFFFF00) | 1, r2 = the result of the second stream call
//
//   this->0x08 &= 0xFFFFFFBF;                                      // loaded before the first call (`mov edx,[esi+8]`), stored right before it
//   stream.0x0042BDE0(this + 0x72);                                // __thiscall on the STREAM (ECX = stream), 1 stack argument (RET 4): the pointer to the member (`lea eax,[esi+0x72]`)
//   r2 = stream.0x0042BDE0(this + 0x76);
//   return (r2 & 0xFFFFFF00) | 1;                                  // `mov al,1`: bits 8..31 of the last callee's EAX stay
//
// Callee-EAX: 0x0042BDE0 (23 bytes) ends `mov eax,esi ; pop esi ; ret 4` with ESI = ECX = the stream: EAX is written in full on its only path (= the stream pointer), no preload needed.
// No direct caller (vtable slot only): the convention comes from the asm (`mov edi,[esp+0xc]` after two pushes = the stream, `mov esi,ecx`, `ret 4`).
// Verified in the function lab (tests/lab/FUN_00500830.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00500830(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    const uint32_t p1 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + 0x72));
    h2::wr<uint32_t>(self, 0x8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p1);
    const uint32_t p2 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + 0x76));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, stream, p2);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

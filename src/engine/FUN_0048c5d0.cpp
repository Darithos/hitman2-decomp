// FUN_0048c5d0 -- 0x0048C5D0 -- checkinside.cpp method (the Save of the class: ZSaveGame* argument): clear bit 0x40 of the flags dword at this+8, then write four values to the save stream.
//
//   uint32_t __thiscall FUN_0048c5d0(void* this, void* stream);       // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this->8 &= ~0x40;                                          // `and dword ptr [esi+8],0xFFFFFFBF`: read-modify-write, before any call
//   0x0042BE00(stream, (uint8_t)this->0x88);                   // stream << byte (`xor eax,eax ; mov al,[esi+0x88]`, ONE stack argument, RET 4)
//   0x0042BE00(stream, (uint8_t)this->0x89);                   // stream << byte
//   0x0042BDC0(stream, this->0x76);                            // stream << dword (ONE stack argument, RET 4)
//   0x0042BDC0(stream, this->0x72);                            // stream << dword
//   return (r & 0xFFFFFF00) | 1;
//
// EAX AT THE RET: `mov al,1` after the last call; 0x0042BDC0 ends in `mov eax,esi` (its ECX) on its only path (read in its asm), so a plain call returns the full EAX.
// Verified in the function lab (tests/lab/FUN_0048c5d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048c5d0(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x88)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x89)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x76));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x72));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

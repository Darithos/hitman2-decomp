// FUN_004afc20 -- 0x004AFC20 -- read three dwords of this (0x76, 0x7A, 0x72) from a stream and clear flag 0x40 (vtable slot only: 0x0064E5B4).
//
//   uint32_t __thiscall FUN_004afc20(void* this, void* stream);          // RET 4; EAX = (EAX left by the third read call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this->0x08 &= ~0x40;
//   0x0042BDE0(stream, &this->0x76);  // __thiscall on the stream, ONE stack argument (RET 4): reads a dword into the pointer through the stream's vtable (+0x18); returns the stream in EAX
//   0x0042BDE0(stream, &this->0x7A);
//   0x0042BDE0(stream, &this->0x72);
//   return (that call's EAX & 0xFFFFFF00) | 1;   // only AL is written by the original: bits 8..31 are the stream pointer 0x0042BDE0 leaves (`mov eax,esi`, every path)
//
// Callee-EAX: 0x0042BDE0 ends with `mov eax,esi` on its only path (full EAX), so a plain call is exact. Verified in the function lab (tests/lab/FUN_004afc20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004afc20(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x76);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x7A);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x72);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

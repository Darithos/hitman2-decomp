// CMetalDetector_Load -- 0x004FF540 -- CMetalDetector::Load (c4_1metaldetector.cpp; data references 0x00655614 / 0x00655EFC): clear bit 6 of the flags dword at this+8 and read the dword member at
// this+0x72 from the stream argument (the stream gets the ADDRESS of the member).
//
//   uint32_t __thiscall CMetalDetector_Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the stream call
//
//   this->0x08 &= 0xFFFFFFBF;                                      // `and dword ptr [ecx+8],0xffffffbf`
//   r = stream.0x0042BDE0(this + 0x72);                            // __thiscall on the STREAM (ECX = stream), 1 stack argument (RET 4): the pointer to the member (`add ecx,0x72 ; push ecx`)
//   return (r & 0xFFFFFF00) | 1;                                   // `mov al,1`: bits 8..31 of the callee's EAX stay
//
// Callee-EAX: 0x0042BDE0 (23 bytes) ends `mov eax,esi ; pop esi ; ret 4` with ESI = ECX = the stream: EAX is written in full on its only path (= the stream pointer), no preload needed.
// No direct caller (vtable slot only): the convention comes from the asm (`mov ecx,[esp+8]` after the push = the stream, `ret 4`).
// Verified in the function lab (tests/lab/CMetalDetector_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMetalDetector_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + 0x72)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

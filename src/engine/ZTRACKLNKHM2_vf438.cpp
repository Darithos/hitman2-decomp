// ZTRACKLNKHM2 vtable slot 438 -- 0x0050D250 -- save: clear flag 0x40 in this+8, write 1 byte at this+0x73 to the save stream, then the bool at this+0x72.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf438(ZTRACKLNKHM2* this, ZSaveGame* stream);   // RET 4; EAX = (result of the 0x0042BE00 call & 0xFFFFFF00) | 1
//
// this->0x08 &= 0xFFFFFFBF;                                // stored BEFORE the stream call
// stream.vf004(this + 0x73, 1);                            // [eax+0x10], 2 stack args (ptr, byte count); result ignored
// r = callThis(0x0042BE00, stream, (uint32_t)(uint8_t)this->0x72);   // stream << bool (__thiscall, RET 4); the byte is read AFTER the vcall
// return (r & 0xFFFFFF00) | 1;                             // `mov al,1` after the call: bits 8..31 are the call's result (0x0042BE00 always returns `mov eax,esi`, the stream)
//
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf438.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf438(void* self, void* /*edx*/, void* stream) {
    wr<uint32_t>(self, 8, rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::vcall<uint32_t>(stream, 4, static_cast<uint8_t*>(self) + 0x73, 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x72)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

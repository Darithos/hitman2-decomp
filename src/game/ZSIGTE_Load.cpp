// ZSIGTE_Load -- 0x004A2FD0 -- sigtecon.cpp: Load(ZSaveGame&): clear flag bit 6 of [this+8], read the state from the stream into the same fields ZSIGTE_Save writes (stream operator>> with the destination ADDRESS):
// dwords this+0x74 / 0x85 / 0x89 / 0x8D / 0x9F (0x0042BDE0), the byte this+0x84 (0x0042BE20), vectors this+0xA7 / 0xB5 / 0xC1 (0x0042BEA0), dwords 0xE5 / 0xE9 / 0xED / 0xF3, the byte 0xFB (BE20), dwords 0xFC / 0x7C;
// then this->vf33() (+0x84, no argument).
//
//   uint32_t __thiscall ZSIGTE_Load(void* this, void* stream);      // RET 4; EAX = (vf33 result & 0xFFFFFF00) | 1   (`mov al,1` after the call)
//
// Every reader is __thiscall on the stream with one stack argument (the destination address), RET 4. The receiver of slot 33 is `this` (not a candidate list: pops 0, no argument pushed).
// Verified in the function lab (tests/lab/ZSIGTE_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSIGTE_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    auto at = [&](uintptr_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + off)); };
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x74));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x84));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x85));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x89));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x8D));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x9F));
    h2::callThis<uint32_t>(0x0042BEA0, stream, at(0xA7));
    h2::callThis<uint32_t>(0x0042BEA0, stream, at(0xB5));
    h2::callThis<uint32_t>(0x0042BEA0, stream, at(0xC1));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0xE5));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0xE9));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0xED));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0xF3));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0xFB));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0xFC));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x7C));
    const uint32_t r = h2::vcall<uint32_t>(self, 33);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
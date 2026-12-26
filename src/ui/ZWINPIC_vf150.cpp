// ZWINPIC vtable slot 150 -- 0x004C4D20 -- save: clear flag bit 0x40 in this+8 and write the two bytes at this+0x84 / this+0x85 to the stream.
//
//   uint32_t __thiscall ZWINPIC_vf150(ZWINPIC* this, ZSaveGame* stream);     // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1
//
// this->8 &= ~0x40;                                                          (one read-modify-write of the dword; done BEFORE the first call)
// callThis(0x0042BE00, stream, (uint32_t)(uint8_t)this->0x84)                (ZSaveGame::operator<<(bool): __thiscall, RET 4; the pushed dword is the byte ZERO-extended)
// r = callThis(0x0042BE00, stream, (uint32_t)(uint8_t)this->0x85)            (byte read after the first call)
// EAX: the original ends with `mov al,1` AFTER the last call, so bits 8..31 of EAX are those of that call's result (0x0042BE00 returns the stream pointer):
// return (r & 0xFFFFFF00) | 1  -- NOT a plain bool/1.
// Verified in the function lab (tests/lab/ZWINPIC_vf150.cpp, full 32-bit EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINPIC_vf150(void* self, void* /*edx*/, void* stream) {
    const uint32_t b84 = rd<uint8_t>(self, 0x84);
    wr<uint32_t>(self, 0x08, rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BE00, stream, b84);
    const uint32_t b85 = rd<uint8_t>(self, 0x85);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, stream, b85);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// CElevatorHouse_Save -- 0x004D2870 -- CElevatorHouse::Save(stream) (elevator.cpp): clear flag 0x40 in [this+8], then write the house's fields to the stream in a fixed order.
//
//   uint32_t __thiscall CElevatorHouse_Save(void* this, void* stream);    // RET 4
//
// Every write is a __thiscall helper on the stream with ONE stack argument (RET 4), read from its asm:
//   0x0042BDC0 write dword (value), 0x0042BD80 write word (zero-extended value), 0x0042BE00 write byte (zero-extended value),
//   0x0042BE80 write 12 bytes (pointer), 0x0042BFF0 write a block through the stream's slot +0x20 (pointer).
// Each of them ends in `mov eax,esi` (returns the stream in all of EAX on its only path).
//
// EAX AT THE RET: `mov al,1` after the last call: (result of the last 0x0042BD80 call & 0xFFFFFF00) | 1. The callee always writes all of EAX, so the C++ value is the original's.
// Verified in the function lab (tests/lab/CElevatorHouse_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall CElevatorHouse_Save(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    auto dw = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, off)); };
    auto wd = [&](uint32_t off) { return h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(rd<uint16_t>(self, off))); };
    auto blk = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BFF0, stream, s + off); };
    dw(0x72);
    dw(0x76);
    wd(0x1D2);
    wd(0x1D4);
    dw(0x1D6);
    dw(0x1DA);
    dw(0x1DE);
    dw(0x1E6);
    wd(0x296);
    wd(0x298);
    wd(0x29A);
    wd(0x29C);
    wd(0x29E);
    wd(0x2A0);
    dw(0x2A4);
    dw(0x2A8);
    h2::callThis<uint32_t>(0x0042BE80, stream, s + 0x2AC);
    blk(0x1EA);
    blk(0x7A);
    blk(0x126);
    dw(0x1E2);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x2B8)));
    const uint32_t r = wd(0x2A2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// CElevatorHouse_Load -- 0x004D29E0 -- CElevatorHouse::Load(stream) (elevator.cpp): clear flag 0x40 in [this+8], then read the house's fields from the stream in a fixed order
// (the mirror of CElevatorHouse_Save 0x004D2870).
//
//   uint32_t __thiscall CElevatorHouse_Load(void* this, void* stream);    // RET 4
//
// Every read is a __thiscall helper on the stream with ONE stack argument (a destination pointer into this, RET 4), read from its asm:
//   0x0042BDE0 read dword, 0x0042BDA0 read word, 0x0042BE20 read byte, 0x0042BEA0 read 12 bytes, 0x0042C010 read a block through the stream's slot +0x28.
// Each of them ends in `mov eax,esi` (returns the stream in all of EAX on its only path).
//
// EAX AT THE RET: `mov al,1` after the last call: (result of the last 0x0042BDA0 call & 0xFFFFFF00) | 1. The callee always writes all of EAX, so the C++ value is the original's.
// Verified in the function lab (tests/lab/CElevatorHouse_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CElevatorHouse_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    auto dw = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BDE0, stream, s + off); };
    auto wd = [&](uint32_t off) { return h2::callThis<uint32_t>(0x0042BDA0, stream, s + off); };
    auto blk = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042C010, stream, s + off); };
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
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0x2AC);
    blk(0x1EA);
    blk(0x7A);
    blk(0x126);
    dw(0x1E2);
    h2::callThis<uint32_t>(0x0042BE20, stream, s + 0x2B8);
    const uint32_t r = wd(0x2A2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

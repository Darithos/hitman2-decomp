// ZWINPIC vtable slot 151 -- 0x004C4D60 -- load: clear flag bit 0x40 in this+8, call own vf33, read the two bytes at this+0x84 / this+0x85 from the stream.
//
//   uint32_t __thiscall ZWINPIC_vf151(ZWINPIC* this, ZLoadGame* stream);     // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1
//
// this->8 &= ~0x40;                                                          (one read-modify-write of the dword; done BEFORE vf33)
// this.vf33();                                                               (displacement 0x84, no arguments, result ignored)
// callThis(0x0042BE20, stream, &this->0x84)                                  (ZLoadGame::operator>>(bool*): __thiscall, RET 4)
// r = callThis(0x0042BE20, stream, &this->0x85)
// EAX: the original ends with `mov al,1` AFTER the last call, so bits 8..31 of EAX are those of that call's result (0x0042BE20 returns the stream pointer):
// return (r & 0xFFFFFF00) | 1  -- NOT a plain bool/1.
// Verified in the function lab (tests/lab/ZWINPIC_vf151.cpp, full 32-bit EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINPIC_vf151(void* self, void* /*edx*/, void* stream) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint32_t>(self, 0x08, rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::vcall<uint32_t>(self, 33);
    h2::callThis<uint32_t>(0x0042BE20, stream, me + 0x84u);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE20, stream, me + 0x85u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

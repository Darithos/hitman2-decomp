// ZWINPIC vtable slot 135 -- 0x004C4730 -- load: read five fields of this from the load stream, toggle bit 0 of this+0x18, notify through two own virtual methods.
//
//   uint32_t __thiscall ZWINPIC_vf135(ZWINPIC* this, ZLoadGame* stream);     // RET 4; EAX = the result of the LAST call (this.vf136)
//
// callThis(0x0042BDE0, stream, &this->0x34)        (ZLoadGame::operator>>(int*): __thiscall, RET 4, results ignored)
// callThis(0x0042BDE0, stream, &this->0x38)
// this->0x30 = stream.vf11();   this->0x3C = stream.vf11();   this->0x40 = stream.vf11();            (slot 11 = displacement 0x2C, no arguments; each result stored at once)
// old = this->0x18;  this->0x18 = old ^ 1;
// this.vf139(old);                                                                                    (displacement 0x22C, 1 argument)
// r = this.vf136(this->0x1C, (uint8_t)this->0x94);                                                    (displacement 0x220, 2 arguments: C order (this->0x1C, zero-extended byte))
// this->0x95 = 1;                                                                                     (one byte; does not touch EAX)
// return r;
// Every field is read at the moment the original reads it (the virtual calls may change them). Verified in the function lab (tests/lab/ZWINPIC_vf135.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINPIC_vf135(void* self, void* /*edx*/, void* stream) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0042BDE0, stream, me + 0x34u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, me + 0x38u);
    wr<uint32_t>(self, 0x30, h2::vcall<uint32_t>(stream, 11));
    wr<uint32_t>(self, 0x3C, h2::vcall<uint32_t>(stream, 11));
    wr<uint32_t>(self, 0x40, h2::vcall<uint32_t>(stream, 11));
    const uint32_t old = rd<uint32_t>(self, 0x18);
    wr<uint32_t>(self, 0x18, old ^ 1u);
    h2::vcall<uint32_t>(self, 139, old);
    const uint32_t flag = rd<uint8_t>(self, 0x94);
    const uint32_t link = rd<uint32_t>(self, 0x1C);
    const uint32_t r = h2::vcall<uint32_t>(self, 136, link, flag);
    wr<uint8_t>(self, 0x95, 1);
    return r;
}

} // namespace h2::impl

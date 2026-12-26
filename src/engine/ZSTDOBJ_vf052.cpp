// ZSTDOBJ vtable slot 52 -- 0x00455180 -- call the base handler (ZSTDOBJ_vf047), then clear bit 0 of this->0x14 unless one of bits 1..3 is set.
//
//   uint32_t __thiscall ZSTDOBJ_vf052(ZSTDOBJ* this, uint32_t arg);        // RET 4; EAX = the value of this->0x14 AFTER the call, with bit 0 cleared when (v & 0xE) == 0
//
// 0x004551A0(this, arg)                  (__thiscall, RET 4; ZSTDOBJ_vf047; result ignored; it may change this->0x14, which is therefore read AFTER the call)
// v = this->0x14;
// if ((v & 0xE) == 0) { v &= 0xFFFFFFFE; this->0x14 = v; }        (`test al,0xe` tests the low byte only: bits 1..3)
// return v;                              (EAX still holds v on both paths -- the modified value on the store path)
// Verified in the function lab (tests/lab/ZSTDOBJ_vf052.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSTDOBJ_vf052(void* self, void* /*edx*/, uint32_t arg) {
    h2::callThis<void>(0x004551A0, self, arg);
    uint32_t v = rd<uint32_t>(self, 0x14);
    if ((v & 0xEu) == 0) {
        v &= 0xFFFFFFFEu;
        wr<uint32_t>(self, 0x14, v);
    }
    return v;
}

} // namespace h2::impl

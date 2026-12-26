// ZLNKOBJ vtable slot 191 -- 0x0047D140 -- does record `idx` have flag bit 0x01 or 0x02 set?
// 
//   bool __thiscall ZLNKOBJ_vf191(ZLNKOBJ* this, int32_t idx);               // RET 4;  records are 24 bytes at this->+0x1C, flags byte at +4
//
// Verified in the function lab (tests/lab/ZLNKOBJ_vf191.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZLNKOBJ_vf191(void* self, void* /*edx*/, int32_t idx) {
    const uint8_t* records = static_cast<const uint8_t*>(rdp(self, 0x1C));
    return (rd<uint8_t>(records, static_cast<uint32_t>(idx) * 24u + 4) & 0x3) != 0;
}

} // namespace h2::impl

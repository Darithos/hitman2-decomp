// ZLNKOBJ vtable slot 190 -- 0x0047D160 -- for a record with flag bit 0x01 / 0x02 set and a linked object (record +0x14), return that object's dword at +0x14.
// 
//   uint32_t __thiscall ZLNKOBJ_vf190(ZLNKOBJ* this, int32_t idx);           // RET 4;  records are 24 bytes at this->+0x1C, flags byte at +4
// 
// Returns 0 when the link is null or neither flag bit is set.
//
// Verified in the function lab (tests/lab/ZLNKOBJ_vf190.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf190(void* self, void* /*edx*/, int32_t idx) {
    const uint8_t* rec = static_cast<const uint8_t*>(rdp(self, 0x1C)) + static_cast<uint32_t>(idx) * 24u;
    void* link = rdp(rec, 0x14);
    if (link && (rd<uint8_t>(rec, 4) & 0x3)) return rd<uint32_t>(link, 0x14);
    return 0;
}

} // namespace h2::impl

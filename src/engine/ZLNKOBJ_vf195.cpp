// ZLNKOBJ vtable slot 195 -- 0x0047E350 -- clear the pointer field of every record whose flag bits 0..1 are both clear.
//
//   uint32_t __thiscall ZLNKOBJ_vf195(ZLNKOBJ* this);                        // RET; RETURNS the leftover record cursor (see EAX AUDIT), callers read EAX
//
// records = this->+0x1C (24-byte stride), count = this->+0x20 (re-read after every record, loop ends when index == count, so a count that
// becomes unequal to the index mid-loop would run away; the original does the same). For each record: if (byte at +0x04 & 3) == 0 then the
// dword at +0x10 is set to 0.
//
// EAX AUDIT: EAX is the record cursor of the original (EAX = this->+0x1C on entry, ESI = this->+0x20). Count == 0: returns this->+0x1C unchanged. Otherwise
// the cursor is advanced to records + 0x10 and then by 0x18 per record: at the loop exit EAX = records + 0x10 + 0x18 * (number of records visited).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf195.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf195(void* self, void* /*edx*/) {
    uint8_t* rec = static_cast<uint8_t*>(rdp(self, 0x1C));
    if (rd<uint32_t>(self, 0x20) == 0) return reinterpret_cast<uint32_t>(rec);   // the original's EAX is still the +0x1C field
    uint32_t i = 0;
    do {
        if ((rd<uint8_t>(rec, 0x04) & 3) == 0) wr<uint32_t>(rec, 0x10, 0);
        rec += 0x18;
        ++i;
    } while (i != rd<uint32_t>(self, 0x20));
    return reinterpret_cast<uint32_t>(rec) + 0x10;                              // the original's cursor points at the +0x10 field (one record past the last)
}

} // namespace h2::impl

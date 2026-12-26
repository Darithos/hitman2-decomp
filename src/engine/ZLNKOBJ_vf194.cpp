// ZLNKOBJ vtable slot 194 -- 0x0047E380 -- reset every record: call vf198(i, 0) for each, zero five fields of each record, then notify the helper at this+0x6C.
//
//   uint32_t __thiscall ZLNKOBJ_vf194(ZLNKOBJ* this);                        // RET; RETURNS the 0x006138E0 result (callers read EAX)
//
// records = this->+0x1C (24-byte stride), count = this->+0x20.
//   1. for (i = 0; i != count; ++i) this.vf198(i, 0);        // slot 198 (0x318), RET 8; the count is re-read after every call (the loop ends on i == count)
//   2. for each record (records pointer read once, count re-read after every record, loop ends on index == count):
//          rec+0x0C = rec+0x10 = rec+0x14 = rec+0x00 = rec+0x04 = 0           // in that order (dword stores)
//   3. return callThis(0x006138E0, this->+0x6C, this);       // RET 4 (1 stack arg); its result stays in EAX
// Both loops are skipped when the count is zero when they start. A count that is not reachable by counting up would run ~4 billion times (same as the original).
// EAX AT THE RET: the result of the 0x006138E0 call, in full.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf194.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf194(void* self, void* /*edx*/) {
    uint32_t n = rd<uint32_t>(self, 0x20);
    if (n != 0) {
        uint32_t i = 0;
        do {
            h2::vcall<uint32_t>(self, 198, i, 0u);
            n = rd<uint32_t>(self, 0x20);
            ++i;
        } while (i != n);
    }
    n = rd<uint32_t>(self, 0x20);
    uint8_t* rec = static_cast<uint8_t*>(rdp(self, 0x1C));
    if (n != 0) {
        uint32_t k = 0;
        do {
            wr<uint32_t>(rec, 0x0C, 0u);
            wr<uint32_t>(rec, 0x10, 0u);
            wr<uint32_t>(rec, 0x14, 0u);
            wr<uint32_t>(rec, 0x00, 0u);
            wr<uint32_t>(rec, 0x04, 0u);
            n = rd<uint32_t>(self, 0x20);
            rec += 0x18;
            ++k;
        } while (k != n);
    }
    return h2::callThis<uint32_t>(0x006138E0, rdp(self, 0x6C), self);
}

} // namespace h2::impl

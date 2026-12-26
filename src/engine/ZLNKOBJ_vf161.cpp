// ZLNKOBJ vtable slot 161 -- 0x0047CD50 -- set / clear flag bit 0x08 of record `idx` in the record array, keeping record 0 as the "any set" summary.
//
//   uint32_t __thiscall ZLNKOBJ_vf161(ZLNKOBJ* this, int32_t idx, bool flag);    // RET 8; only the low byte of `flag` is used; EAX: see below
//
// Records are 24 bytes at this->+0x1C, count at this->+0x20; each record's flags dword is at +4.
//   bit = (rec.flags >> 3) & 1;  if (flag == bit) return.
//   flag != 0: record 0 flags |= 8;  rec.flags |= 8.
//   flag == 0: rec.flags &= ~8;  if none of records 1..count-1 has bit 8, record 0 flags &= ~8.   (count must be >= 1)
//
// EAX AT THE RET (the same on every path; it was declared void until 2026-10-11): the original loads EAX = idx, does LEA EAX,[EAX+EAX*2] (= idx * 3, 32-bit wrap) and later
// `MOV AL,DL ; SHR AL,3 ; AND AL,1` with DL the low byte of the record's flags read at the start. Only AL is written there and nothing touches EAX afterwards, so
//   EAX = ((idx * 3) & 0xFFFFFF00) | bit        (bit = the record's flag bit 3 as it was BEFORE the update, 0 or 1)
// i.e. a junk-looking upper 24 bits that callers may or may not look at; reproduced exactly.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf161.cpp, full EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf161(void* self, void* /*edx*/, int32_t idx, uint8_t flag) {
    uint8_t* records = static_cast<uint8_t*>(rdp(self, 0x1C));
    uint8_t* rec = records + static_cast<uint32_t>(idx) * 24u;
    const uint32_t flags = rd<uint32_t>(rec, 4);
    const uint8_t bit = (flags >> 3) & 1;
    const uint32_t eax = ((static_cast<uint32_t>(idx) * 3u) & 0xFFFFFF00u) | bit;       // LEA EAX,[EAX*3] ; MOV AL,DL ; SHR AL,3 ; AND AL,1
    if (flag == bit) return eax;
    if (flag != 0) {
        wr<uint32_t>(records, 4, rd<uint32_t>(records, 4) | 0x8u);
        wr<uint32_t>(rec, 4, rd<uint32_t>(rec, 4) | 0x8u);
        return eax;
    }
    wr<uint32_t>(rec, 4, flags & ~0x8u);
    const uint32_t count = rd<uint32_t>(self, 0x20);
    uint32_t j = 1;
    if (count != 1) {
        const uint8_t* p = static_cast<const uint8_t*>(rdp(self, 0x1C)) + 0x1C;       // flags of record 1
        do {
            if (*p & 0x8) break;
            ++j;
            p += 0x18;
        } while (j != count);
    }
    if (j == count) {
        uint8_t* first = static_cast<uint8_t*>(rdp(self, 0x1C));
        wr<uint32_t>(first, 4, rd<uint32_t>(first, 4) & ~0x8u);
    }
    return eax;
}

} // namespace h2::impl

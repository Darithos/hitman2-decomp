// ZLNKOBJ vtable slot 196 -- 0x0047E3E0 -- for every active record whose object does NOT match the given name, send that object the message 0x7E967699.
//
//   uint32_t __thiscall ZLNKOBJ_vf196(ZLNKOBJ* this, const char* name);      // RET 4; RETURNS the (last re-read) record count, callers read EAX
//
// records = this->+0x1C (24-byte stride; the pointer is read once), count = this->+0x20 (re-read after every record; the loop ends on index == count).
// For each record: if (byte at rec+4 & 1) and (obj = dword at rec+0x14) != 0:
//     if (0x005B2020(ECX = obj+0x4C, EDX = name) == 0)  callThis(0x0047B9B0, obj, 0x7E967699);   // 0x005B2020: register convention (ECX, EDX), plain RET, EAX tested in full
//                                                                                              // 0x0047B9B0: __thiscall, RET 4
// EAX AT THE RET: the last value read from this->+0x20 (the loop exit compares it to the index; with a count of 0 the early-out leaves EAX = 0 = the count).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf196.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf196(void* self, void* /*edx*/, uint32_t name) {
    uint32_t n = rd<uint32_t>(self, 0x20);
    if (n == 0) return n;
    const uint8_t* rec = static_cast<const uint8_t*>(rdp(self, 0x1C));      // read once, then advanced by 0x18 per record
    uint32_t i = 0;
    do {
        if ((rd<uint8_t>(rec, 0x04) & 1) != 0) {
            void* const obj = rdp(rec, 0x14);
            if (obj != nullptr) {
                const uint32_t r = reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t)>(h2::resolveCall(0x005B2020))(
                    static_cast<uint8_t*>(obj) + 0x4C, name);
                if (r == 0) h2::callThis<uint32_t>(0x0047B9B0, obj, 0x7E967699u);
            }
        }
        n = rd<uint32_t>(self, 0x20);
        rec += 0x18;
        ++i;
    } while (i != n);
    return n;
}

} // namespace h2::impl

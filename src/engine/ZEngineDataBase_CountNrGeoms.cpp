// ZEngineDataBase::CountNrGeoms -- 0x0041F030 -- add up the number of geoms and the memory they need, from a table of {class id, count, count2} records.
//
//   uint32_t __thiscall CountNrGeoms(ZEngineDataBase* this, uint32_t* total, uint32_t* bytes, SGeomTypeCount* table, uint32_t n);   // RET 0x10; EAX = the new *total (full EAX)
//
// if (this->0xAD8 == 0) { ++*total; *bytes += 0x60; }
// if (n != 0) {
//     keep = 0x005FA140() & 0xFF;                                // cdecl, no args (`mov al,1; ret`); only AL (BL) is used. It preserves EDX, which the original relies on.
//     for (rec = table; n; --n, ++rec) {                         // record = { id, count, count2 } = 12 bytes
//         *total += rec->count;
//         cls = 0x00422BD0(sys->0x98 /*ECX*/, rec->id);          // __thiscall, 1 stack arg (RET 4): class-info node or 0; sys = [0x006A8C64] (global POINTER, re-read every iteration)
//         sz = ((cls ? cls->0x18 : 0x18) + 15) & ~15;
//         *bytes = *bytes + rec->count * sz;                     // rec->count and *bytes are read AFTER the call
//         if (keep == 0) *bytes = *bytes - rec->count2 * sz;     // (a second store)
//     }
// }
// *bytes += 0x7800;
// *total += 0x112;  return *total;                               // EAX = the value just stored
// Global read: 0x006A8C64 (pointer, once per record). Verified in the function lab (tests/lab/ZEngineDataBase_CountNrGeoms.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_CountNrGeoms(void* self, void* /*edx*/, void* total, void* bytes, const void* table, uint32_t n) {
    if (h2::rd<uint32_t>(self, 0xAD8) == 0) {
        h2::wr<uint32_t>(total, 0, h2::rd<uint32_t>(total, 0) + 1u);
        h2::wr<uint32_t>(bytes, 0, h2::rd<uint32_t>(bytes, 0) + 0x60u);
    }
    if (n != 0) {
        const bool keep = (h2::callCdecl<uint32_t>(0x005FA140) & 0xFFu) != 0;
        const uint8_t* rec = static_cast<const uint8_t*>(table);
        for (uint32_t k = n; k != 0; --k, rec += 12) {
            h2::wr<uint32_t>(total, 0, h2::rd<uint32_t>(total, 0) + h2::rd<uint32_t>(rec, 4));
            const uint32_t id = h2::rd<uint32_t>(rec, 0);
            const void* const sys = h2::gp(0x006A8C64);
            const void* const cls = h2::callThis<const void*>(0x00422BD0, h2::rdp(sys, 0x98), id);
            uint32_t sz = cls ? h2::rd<uint32_t>(cls, 0x18) : 0x18u;
            sz = (sz + 0xFu) & 0xFFFFFFF0u;
            uint32_t v = h2::rd<uint32_t>(rec, 4) * sz + h2::rd<uint32_t>(bytes, 0);
            h2::wr<uint32_t>(bytes, 0, v);
            if (!keep) {
                v -= h2::rd<uint32_t>(rec, 8) * sz;
                h2::wr<uint32_t>(bytes, 0, v);
            }
        }
    }
    h2::wr<uint32_t>(bytes, 0, h2::rd<uint32_t>(bytes, 0) + 0x7800u);
    const uint32_t r = h2::rd<uint32_t>(total, 0) + 0x112u;
    h2::wr<uint32_t>(total, 0, r);
    return r;
}

} // namespace h2::impl

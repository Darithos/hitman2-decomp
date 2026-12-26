// ZWINDOWS::vf178 -- 0x004BD270 -- collect the entries of the embedded collection at this+0x98 that match the message and hand each to vf71 until the message's byte 0x10 turns non-zero.
//
//   bool __thiscall ZWINDOWS_vf178(ZWINDOWS* this, void* msg);                                        // RET 4
//
// list = this + 0x98;  list.vf18(&cookie);
// for (e = list.vf21(&cookie); e; e = list.vf21(&cookie))
//     if ((msg->4 & e->8) && (!e->0x10 || e->0xC == msg->8)) rec[n++] = {e->4, e->8, e->0xC, e->0x10};          // 13-byte records in a 0x330-byte local
// for (i = 0; i < n; ++i) { this.vf71(rec[i].dword0, 0x8000, msg);  if (msg->0x10) return true; }  return false;
// (Only the first dword of each record is ever used again; the original's local holds at most 63 records -- more would overflow its stack frame; this
// version keeps 64 first dwords and drops the rest.) Verified in the function lab (tests/lab/ZWINDOWS_vf178.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZWINDOWS_vf178(void* self, void* /*edx*/, void* msg) {
    uint32_t first[64];
    int32_t n = 0;
    uint8_t* const list = static_cast<uint8_t*>(self) + 0x98;
    if (list != nullptr) {
        uint32_t cookie[3];
        h2::vcall<void>(list, 18, &cookie[0]);
        void* e = h2::vcall<void*>(list, 21, &cookie[0]);
        while (e != nullptr) {
            if ((rd<uint32_t>(msg, 4) & rd<uint32_t>(e, 8)) != 0) {
                bool take = true;
                if (rd<uint8_t>(e, 0x10) != 0) take = (rd<uint32_t>(e, 0xC) == rd<uint32_t>(msg, 8));
                if (take && n < 64) first[n++] = rd<uint32_t>(e, 4);
            }
            e = h2::vcall<void*>(list, 21, &cookie[0]);
        }
    }
    for (int32_t i = 0; i < n; ++i) {
        h2::vcall<void>(self, 71, first[i], 0x8000u, msg);
        if (rd<uint8_t>(msg, 0x10) != 0) return true;
    }
    return false;
}

} // namespace h2::impl

// FUN_005fab60 -- 0x005FAB60 -- state-change method of the engine-database worker object (enginedatabase.cpp): mark the object "busy" and, for mode 1 or 2, clear one slot / all slots of a table.
//
//   uint32_t __thiscall FUN_005fab60(void* this, uint32_t mode);       // RET 4
//
//   byte [this+0x11] = 1; byte [this+0x10] = 0;
//   if (mode == 1) {
//       idx = [this+0x2F];  [this + 0x1A + 4*idx] = 0;  byte [this+0x49] = 0;  [this+0x4F] = 1;       return idx;                  // EAX = [this+0x2F] as read BEFORE the store
//   }
//   if (mode == 2) {
//       n = [this+0x2B];  k = 0;
//       if (n > 0 /*signed*/) { p = this + 0x1A;  do { [p] = 0; lim = [this+0x2B]; ++k; p += 4; } while (k < lim /*signed*/); }     // bound RE-READ each pass (the stores can reach this+0x2B)
//       [this+0x4F] = [this+0x2B];  byte [this+0x49] = 0;                                                                         return k;                    // EAX = passes (0 when skipped)
//   }
//   return mode;                                                                                                                     // EAX = the argument (never overwritten)
// Alignment filler INSIDE the size: `lea esp,[esp]` (7 bytes) at 0x005FAB99, executed when the table loop is entered (the C++ version does not reproduce it).
// Verified in the function lab (tests/lab/FUN_005fab60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fab60(void* self, void* /*edx*/, uint32_t mode) {
    h2::wr<uint8_t>(self, 0x11, 1);
    h2::wr<uint8_t>(self, 0x10, 0);
    if (mode == 1u) {
        const uint32_t idx = h2::rd<uint32_t>(self, 0x2F);
        h2::wr<uint32_t>(self, 0x1A + 4u * idx, 0u);
        h2::wr<uint8_t>(self, 0x49, 0);
        h2::wr<uint32_t>(self, 0x4F, 1u);
        return idx;
    }
    if (mode == 2u) {
        const int32_t n = h2::rd<int32_t>(self, 0x2B);
        int32_t k = 0;
        if (n > 0) {
            uint32_t off = 0x1A;
            int32_t lim;
            do {
                h2::wr<uint32_t>(self, off, 0u);
                lim = h2::rd<int32_t>(self, 0x2B);
                ++k;
                off += 4;
            } while (k < lim);
        }
        h2::wr<uint32_t>(self, 0x4F, h2::rd<uint32_t>(self, 0x2B));
        h2::wr<uint8_t>(self, 0x49, 0);
        return static_cast<uint32_t>(k);
    }
    return mode;
}

} // namespace h2::impl

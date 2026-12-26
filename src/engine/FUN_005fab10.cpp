// FUN_005fab10 -- 0x005FAB10 -- reset method of the engine-database worker object (enginedatabase.cpp): copy two fields, clear a set of flags/counters and zero a counted array.
//
//   uint32_t __thiscall FUN_005fab10(void* this);       // plain RET, no stack argument; EAX = see below
//
//   [this+0x08] = [this+0x3B];  [this+0x37] = [this+0x27];            // both source dwords are read first
//   n = [this+0x2B];                                                   // read after the first store, before the other stores
//   [this+0x0C] = 0; byte [this+0x49] = 0; [this+0x4B] = 0; [this+0x53] = 0; [this+0x4F] = 0; [this+0x22] = 0; [this+0x57] = 0; byte [this+0x26] = 0;
//   if (n > 0 /*signed*/) {
//       p = this + 0x12;  i = 0;
//       do { [p+8] = 0; [p] = 0; lim = [this+0x2B]; ++i; p += 4; } while (i < lim /*signed*/);     // the bound is RE-READ every pass: the zero stores reach this+0x2B after ~5 passes
//   }
//   byte [this+0x10] = 0; byte [this+0x4A] = 0;
//   EAX at the RET: the pointer p after the loop (this + 0x12 + 4*passes) when the loop ran, else n (the value read from [this+0x2B]).
// Verified in the function lab (tests/lab/FUN_005fab10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fab10(void* self, void* /*edx*/) {
    const uint32_t v3b = h2::rd<uint32_t>(self, 0x3B);
    const uint32_t v27 = h2::rd<uint32_t>(self, 0x27);
    h2::wr<uint32_t>(self, 0x08, v3b);
    const int32_t n = h2::rd<int32_t>(self, 0x2B);
    h2::wr<uint32_t>(self, 0x37, v27);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint8_t>(self, 0x49, 0);
    h2::wr<uint32_t>(self, 0x4B, 0u);
    h2::wr<uint32_t>(self, 0x53, 0u);
    h2::wr<uint32_t>(self, 0x4F, 0u);
    h2::wr<uint32_t>(self, 0x22, 0u);
    h2::wr<uint32_t>(self, 0x57, 0u);
    h2::wr<uint8_t>(self, 0x26, 0);
    uint32_t result = static_cast<uint32_t>(n);
    if (n > 0) {
        uint32_t off = 0x12;
        int32_t i = 0;
        int32_t lim;
        do {
            h2::wr<uint32_t>(self, off + 8, 0u);
            h2::wr<uint32_t>(self, off, 0u);
            lim = h2::rd<int32_t>(self, 0x2B);
            ++i;
            off += 4;
        } while (i < lim);
        result = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + off;
    }
    h2::wr<uint8_t>(self, 0x10, 0);
    h2::wr<uint8_t>(self, 0x4A, 0);
    return result;
}

} // namespace h2::impl

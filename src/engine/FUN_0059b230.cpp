// FUN_0059b230 -- 0x0059B230 (timeslicing.h) -- visit the 8 x 8 sub-cells of a grid cell: for each, build its unit box
// (min = (x0 + x, y0 + row, z0), max = min + (1, 1, 1)), ask an optional filter, gather the cell's per-level occupancy bits from the
// bit planes, and hand everything to an optional visitor; the visitors' results are summed.
//
//   uint32_t __thiscall FUN_0059b230(void* this, Filter* filter, uint32_t a2, uint32_t a3, Visitor* visitor, uint8_t stopAfterFirst,
//                                    const uint16_t* cell, uint32_t a7, int32_t x0, int32_t y0, int32_t z0, uint32_t a11, uint32_t a12,
//                                    uint32_t a13);   // RET 0x34 (13 dwords); EAX = the sum of the visitor results
//   R = *(this+0x59) + 12 * *cell (once); planes = *(this+0x71) + 4 * word(this+0x29) * word(R+6) (once)
//   for row 0..7, x 0..7 (row-major; bit index i = 8*row + x):
//     if filter && (AL of filter->slot 0 (this, *cell, &min, &max)) == 0: next
//     v = 0; if word(R+6) != 0: n = *(this+0x47); pos = 64*n + i - 64; for n steps (none when n <= 0 as signed):
//        v = 2*v | (planes[pos >> 5 (arithmetic) - 2*k] >> (pos & 31)) & 1
//     if visitor: sum += visitor->slot 0 (this, &v, word(R+0xA) + i, &min, &max, a7 - 1, *cell)
//     if (uint8_t)stopAfterFirst: return sum
// a2, a3, a11, a12, a13 are not read (a11..a13 are copied into frame slots that are overwritten before any use). The original keeps
// sum, v, x and the row in its own argument slots a9, a11, a12, a13 (writes own arg slot, callee-pop RET 0x34): this version uses locals
// (the visitor gets the address of a local v instead of the a11 slot). Filter / visitor slot 0 pop 4 / 7 dwords (inferred from the
// balanced stack: no correction after either call); receivers unknown slot 0. pad 0x0059B2BE(2 bytes, executed) not reproduced.
//
// Verified in the function lab (tests/lab/FUN_0059b230.cpp), full EAX compared.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059b230(void* self, void* /*edx*/, void* filter, uint32_t /*a2*/, uint32_t /*a3*/, void* visitor,
                                 uint32_t stopAfterFirst, const void* cell, uint32_t a7, uint32_t x0, uint32_t y0, uint32_t z0,
                                 uint32_t /*a11*/, uint32_t /*a12*/, uint32_t /*a13*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint8_t* const R = static_cast<uint8_t*>(h2::rdp(s, 0x59)) + 12u * h2::rd<uint16_t>(cell, 0);
    uint8_t* const planes = static_cast<uint8_t*>(h2::rdp(s, 0x71)) +
                            4u * (static_cast<uint32_t>(h2::rd<uint16_t>(s, 0x29)) * h2::rd<uint16_t>(R, 6));
    uint32_t sum = 0;
    uint32_t vmin[3];
    uint32_t vmax[3];
    uint32_t y = y0;
    for (uint32_t row = 0; row < 0x40; row += 8, ++y) {
        for (uint32_t x = 0; x < 8; ++x) {
            vmin[0] = x0 + x;
            vmax[0] = x0 + x + 1;
            vmax[1] = y + 1;
            vmin[1] = y;
            vmin[2] = z0;
            vmax[2] = z0 + 1;
            if (filter) {
                const uint32_t ok = h2::vcall<uint32_t>(filter, 0, self, static_cast<uint32_t>(h2::rd<uint16_t>(cell, 0)),
                                                        static_cast<void*>(vmin), static_cast<void*>(vmax));
                if ((ok & 0xFFu) == 0) continue;
            }
            const uint32_t i = row + x;
            uint32_t v = 0;
            if (h2::rd<uint16_t>(R, 6) != 0) {
                const int32_t n = static_cast<int32_t>(h2::rd<uint32_t>(s, 0x47));
                const int32_t pos = static_cast<int32_t>(static_cast<uint32_t>(n) * 64u + i - 0x40u);
                const uint32_t sh = static_cast<uint32_t>(pos) & 31u;
                uint8_t* p = planes + 4 * (pos >> 5);
                if (static_cast<int32_t>(static_cast<uint32_t>(n) - 1u) >= 0) {
                    for (int32_t k = n; k != 0; --k) {
                        v = (v * 2u) | ((static_cast<uint32_t>(static_cast<int32_t>(h2::rd<uint32_t>(p, 0)) >> sh)) & 1u);
                        p -= 8;
                    }
                }
            }
            const uint32_t idx = h2::rd<uint16_t>(R, 0xA) + i;
            if (visitor) {
                sum += h2::vcall<uint32_t>(visitor, 0, self, static_cast<void*>(&v), idx, static_cast<void*>(vmin),
                                           static_cast<void*>(vmax), a7 - 1u, static_cast<uint32_t>(h2::rd<uint16_t>(cell, 0)));
            }
            if (static_cast<uint8_t>(stopAfterFirst) != 0) return sum;
        }
    }
    return sum;
}

} // namespace h2::impl

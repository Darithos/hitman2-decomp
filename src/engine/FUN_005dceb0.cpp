// FUN_005dceb0 -- 0x005DCEB0 -- push an object-pointer value onto the script value stack: append a cell {payload = a1, tag = 3} and return the new cell.
//
//   uint32_t __thiscall FUN_005dceb0(void* this, uint32_t a1);      // RET 4; callers 0x005D9C7A, 0x005DAA15, 0x005DB0B9
//
//   (this: [this+0] = array of 8-byte cells, [this+8] = count)
//   n = [this+8] ; cell = [this] + n*8 ;                            // `lea eax,[eax+edx*8]`
//   [this+8] = n + 1 ;                                              // the count is stored BEFORE the cell is written (matters when the cell overlaps the stack object itself)
//   [cell] = a1 ; (byte)[cell+4] = 3 ;
//   return cell ;                                                   // EAX = the cell address
//
// Verified in the function lab (tests/lab/FUN_005dceb0.cpp, including a cell that overlaps this). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dceb0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    const uint32_t cell = h2::rd<uint32_t>(self, 0) + n * 8u;
    h2::wr<uint32_t>(self, 8, n + 1u);
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(cell));
    h2::wr<uint32_t>(p, 0, a1);
    h2::wr<uint8_t>(p, 4, 3u);
    return cell;
}

} // namespace h2::impl

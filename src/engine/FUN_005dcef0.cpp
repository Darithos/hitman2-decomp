// FUN_005dcef0 -- 0x005DCEF0 -- push a float onto the script value stack: append a cell {payload = *a1 (raw dword), tag = 2} and return the new cell.
//
//   uint32_t __thiscall FUN_005dcef0(void* this, const uint32_t* a1);   // RET 4; callers 0x005DA5F4, 0x005DB066, 0x005DB2C7, 0x005DB303, 0x005DB527, 0x005DB540
//
//   (this: [this+0] = array of 8-byte cells, [this+8] = count)
//   n = [this+8] ; cell = [this] + n*8 ; [this+8] = n + 1 ;
//   [cell] = *a1 ; (byte)[cell+4] = 2 ;                             // integer moves (no FPU): *a1 is read after the count store and before the cell is written
//   return cell ;                                                   // EAX = the cell address
//
// Verified in the function lab (tests/lab/FUN_005dcef0.cpp, including a1 -> this+8 and a cell that overlaps this). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dcef0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    const uint32_t cell = h2::rd<uint32_t>(self, 0) + n * 8u;
    h2::wr<uint32_t>(self, 8, n + 1u);
    const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a1)), 0);
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(cell));
    h2::wr<uint32_t>(p, 0, v);
    h2::wr<uint8_t>(p, 4, 2u);
    return cell;
}

} // namespace h2::impl

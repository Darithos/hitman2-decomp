// FUN_005c1c00 -- 0x005C1C00 -- pool iterator "push back": convert a slot address back to its index and store it in the u16 index table one position BEFORE the current one.
//
//   uint32_t __thiscall FUN_005c1c00(void* this, uint32_t slotAddr);    // RET 4 (callers FUN_00429C90, Move, Delete, FUN_005C72D0, ...: `push addr; mov ecx,..; call`); EAX = the quotient (all of EAX)
//
//   fields: [+0x00] base, [+0x04] pointer to a u16 index table, [+0x0C] stride, [+0x10] current position
//   q = (slotAddr - [+0x00]) / [+0x0C]                 // unsigned 32-bit DIV, EDX:EAX = 0:dividend; a zero stride is a #DE in the original and here
//   pos = [+0x10] - 1 ; [+0x10] = pos ;
//   table[pos] = (u16)q ;                              // table = [+0x04] read AFTER the position store
//   return q ;                                         // EAX = quotient (the u16 store `mov [..],ax` does not touch EAX); EDX (remainder) and ESI are not part of the contract
//
// Verified in the function lab (tests/lab/FUN_005c1c00.cpp; the zero-stride trap path is not driven). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c1c00(void* self, void* /*edx*/, uint32_t slotAddr) {
    const uint32_t base = h2::rd<uint32_t>(self, 0x00);
    const uint32_t q = (slotAddr - base) / h2::rd<uint32_t>(self, 0x0C);
    const uint32_t pos = h2::rd<uint32_t>(self, 0x10) - 1u;
    h2::wr<uint32_t>(self, 0x10, pos);
    void* const table = h2::rdp(self, 0x04);
    h2::wr<uint16_t>(table, static_cast<uintptr_t>(pos) * 2u, static_cast<uint16_t>(q));
    return q;
}

} // namespace h2::impl

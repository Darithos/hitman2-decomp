// FUN_005e84a0 -- 0x005E84A0 -- scriptvm.cpp: initialise a view onto a packed record: copy the 6-byte header {dword, word}, point at the 16-bit table that follows and compute where the data after it starts.
//
//   uint32_t __thiscall FUN_005e84a0(void* this, const uint8_t* p, uint32_t a2);       // RET 8; EAX = p + 6 + 2 * (count | 1) (the value stored at this+0xA)
//
//   [this+0xE] = a2 ;  [this] = dword [p] ;  word [this+4] = word [p+4] ;  [this+6] = p + 6 ;
//   count = (uint16_t) word [this+4] ;  end = p + 6 + 2 * (count | 1) ;  [this+0xA] = end ;  return end ;
//
// The odd-rounding sequence `and esi,0x80000001 ; jns ; neg ; sbb ; inc ; add` of the original evaluates to count | 1 (count is a zero-extended word, so the sign branch `dec esi ; or esi,-2 ; inc esi`
// at 0x005E84CC..0x005E84D0 is UNREACHABLE: bit 31 of a movzx word is always 0). Verified in the function lab (tests/lab/FUN_005e84a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall FUN_005e84a0(void* self, void* /*edx*/, uint32_t p, uint32_t a2) {
    const void* const src = reinterpret_cast<const void*>(static_cast<uintptr_t>(p));
    wr<uint32_t>(self, 0xE, a2);
    wr<uint32_t>(self, 0, rd<uint32_t>(src, 0));
    wr<uint16_t>(self, 4, rd<uint16_t>(src, 4));
    wr<uint32_t>(self, 6, p + 6u);
    const uint32_t cnt = rd<uint16_t>(self, 4);
    const uint32_t end = p + (cnt | 1u) * 2u + 6u;
    wr<uint32_t>(self, 0xA, end);
    return end;
}

} // namespace h2::impl

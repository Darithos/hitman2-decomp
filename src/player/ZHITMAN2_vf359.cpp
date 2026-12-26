// ZHITMAN2 vtable slot 359 -- 0x0051AEB0 -- map a record's tag byte (and a flag byte) to the address of one of eight constant data blocks (a jump-table switch).
//
//   uint32_t __thiscall ZHITMAN2_vf359(ZHITMAN2* this /*ECX: never read, overwritten by the first instruction*/, const uint8_t* rec, uint32_t a2, uint32_t a3);   // RET 12
//
//   t = rec[0]; f = rec[1];
//   switch (t) {                     // `cmp edx,9 ; ja -> 0` then `jmp [edx*4 + 0x0051AF18]`: 10 entries
//     case 0, 5:  return f ? 0x00686344 : 0x00686330;
//     case 1, 2:  return f ? 0x006862CC : 0x006862BC;
//     case 6:     return 0x006862F0;
//     case 8:     return f ? 0x00686318 : 0x00686300;
//     case 9:     return 0x006862DC;
//     case 3, 4, 7 and t > 9: return 0;
//   }
// Table (read from the exe): [0]=0x51AEC5 [1]=0x51AF03 [2]=0x51AF03 [3]=0x51AF14 [4]=0x51AF14 [5]=0x51AEC5 [6]=0x51AEF3 [7]=0x51AF14 [8]=0x51AEDC [9]=0x51AEFB; 0x51AF14 is the `ret 0xC`
// with EAX = 0 (the `xor eax,eax` at the top). The return values are ADDRESSES of .data blocks (`mov eax,imm32`: not accessed here, so no global fixture): the whole EAX is written on every path.
// a2 / a3 are popped (RET 12) but never read. The tag is read as a zero-extended byte; the flag byte only on the tags that use it.
// Verified in the function lab (tests/lab/ZHITMAN2_vf359.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint32_t ZHITMAN2_vf359_Addr(uintptr_t a) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(a))); }
} // namespace

uint32_t __fastcall ZHITMAN2_vf359(void* /*self*/, void* /*edx*/, const void* rec, uint32_t /*a2*/, uint32_t /*a3*/) {
    const uint32_t t = h2::rd<uint8_t>(rec, 0);
    switch (t) {
    case 0:
    case 5:
        return (h2::rd<uint8_t>(rec, 1) != 0) ? ZHITMAN2_vf359_Addr(0x00686344) : ZHITMAN2_vf359_Addr(0x00686330);
    case 8:
        return (h2::rd<uint8_t>(rec, 1) != 0) ? ZHITMAN2_vf359_Addr(0x00686318) : ZHITMAN2_vf359_Addr(0x00686300);
    case 6:
        return ZHITMAN2_vf359_Addr(0x006862F0);
    case 9:
        return ZHITMAN2_vf359_Addr(0x006862DC);
    case 1:
    case 2:
        return (h2::rd<uint8_t>(rec, 1) != 0) ? ZHITMAN2_vf359_Addr(0x006862CC) : ZHITMAN2_vf359_Addr(0x006862BC);
    default:                                                               // 3, 4, 7 and everything above 9
        return 0u;
    }
}

} // namespace h2::impl

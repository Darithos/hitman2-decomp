// ZPlayer vtable slot 359 -- 0x0045D500 -- map a descriptor's kind byte (and flag byte) to the ADDRESS of one of eight constant records in the exe's .data (0x006862BC..0x00686344).
//
//   uint32_t __thiscall ZPlayer_vf359(ZPlayer* this, const uint8_t* desc, uint32_t a2, uint32_t a3);        // RET 0xC; `this`, a2 and a3 are unused; EAX = an address, or 0
//
// switch (desc[0]) {                                   // movzx edx,byte ptr [ecx]; cmp edx,9; ja default; jmp [edx*4+0x45D568]   (jump table at 0x0045D568, read from the exe)
//     case 0: case 5:  return desc[1] ? 0x00686344 : 0x00686330;
//     case 8:          return desc[1] ? 0x00686318 : 0x00686300;
//     case 6:          return 0x006862F0;
//     case 9:          return 0x006862DC;
//     case 1: case 2:  return desc[1] ? 0x006862CC : 0x006862BC;
//     case 3: case 4: case 7: default (kind > 9):  return 0;
// }
// The jump-table entries by index: 0 -> 0x45D515, 1 -> 0x45D553, 2 -> 0x45D553, 3 -> 0x45D564 (default), 4 -> 0x45D564, 5 -> 0x45D515, 6 -> 0x45D543, 7 -> 0x45D564, 8 -> 0x45D52C, 9 -> 0x45D54B.
// desc[1] is only read for kinds 0, 1, 2, 5 and 8 (a byte test, `test al,al`). Every exit writes ALL of EAX (`mov eax,imm32` / `xor eax,eax`), so EAX is a full uint32_t; the constants are
// ADDRESSES of .data records (h2::gaddr: no memory access). The other ZPlayer-family target of this slot (ZHITMAN2 0x0051AEB0) is a different function.
// Verified in the function lab (tests/lab/ZPlayer_vf359.cpp): every table index 0..9 and 10..255 driven, both flag outcomes. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint32_t ZPlayer_vf359_addr(uintptr_t a) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(a))); }
}

uint32_t __fastcall ZPlayer_vf359(void* /*self*/, void* /*edx*/, const void* desc, uint32_t /*a2*/, uint32_t /*a3*/) {
    const uint32_t kind = h2::rd<uint8_t>(desc, 0);
    if (kind > 9u) return 0u;
    switch (kind) {
        case 0:
        case 5:
            return h2::rd<uint8_t>(desc, 1) != 0 ? ZPlayer_vf359_addr(0x00686344) : ZPlayer_vf359_addr(0x00686330);
        case 8:
            return h2::rd<uint8_t>(desc, 1) != 0 ? ZPlayer_vf359_addr(0x00686318) : ZPlayer_vf359_addr(0x00686300);
        case 6:
            return ZPlayer_vf359_addr(0x006862F0);
        case 9:
            return ZPlayer_vf359_addr(0x006862DC);
        case 1:
        case 2:
            return h2::rd<uint8_t>(desc, 1) != 0 ? ZPlayer_vf359_addr(0x006862CC) : ZPlayer_vf359_addr(0x006862BC);
        default:                                            // 3, 4, 7: the table points them at the `xor eax,eax; ret` exit
            return 0u;
    }
}

} // namespace h2::impl

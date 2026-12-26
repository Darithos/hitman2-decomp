// FUN_005b30b0 -- 0x005B30B0 -- build a run of n spaces in the global scratch buffer 0x006B6A30 and return its address (PrintStatus: `mov ecx,edi ; call`, ZSNDOBJ_vf126).
//
//   void* __fastcall FUN_005b30b0(int32_t n /*ECX*/);     // plain RET, no stack argument; EAX = 0x006B6A30 on every path (`mov eax,0x6b6a30`, the ADDRESS of the buffer, all of EAX)
//
//   if (n > 0) {                                           // `test edx,edx ; jle` SIGNED
//       rep stosd (n >> 2 dwords of 0x20202020) at buf ; rep stosb (n & 3 bytes of 0x20) after them ;   // forward, in this order
//       buf[n] = 0;
//   } else {
//       buf[0] = 0;                                        // `mov byte ptr [eax+0x6b6a30],0` with eax = 0
//   }
//   return buf;
//
// Globals: 0x006B6A30 (written; a char buffer of unknown capacity, INDEXED by n: the lab test declares 0x100 bytes and drives n up to 0xFF). ESI/EDI are saved by the original.
// Verified in the function lab (tests/lab/FUN_005b30b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005b30b0(int32_t n, uint32_t /*edx*/) {
    const uintptr_t buf = 0x006B6A30;
    if (n <= 0) {
        h2::gset<uint8_t>(buf, 0u);
        return h2::gaddr(buf);
    }
    const uint32_t cnt = static_cast<uint32_t>(n);
    uint32_t i = 0;
    for (; i < (cnt >> 2); ++i) h2::gset<uint32_t>(buf + 4u * i, 0x20202020u);
    for (uint32_t j = 0; j < (cnt & 3u); ++j) h2::gset<uint8_t>(buf + 4u * i + j, 0x20u);
    h2::gset<uint8_t>(buf + cnt, 0u);
    return h2::gaddr(buf);
}

} // namespace h2::impl

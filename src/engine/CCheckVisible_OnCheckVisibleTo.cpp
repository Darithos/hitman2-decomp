// CCheckVisible_OnCheckVisibleTo -- 0x0048E4F0 -- CCheckVisible::OnCheckVisibleTo(msg*) (checkvisible.cpp): look the sender up in the seer table (0x0048E760: index through a local, result AL), then
// find the message's second dword in the 200-entry object table (8-byte records at this+0x7E: key, flags) and store into msg+8 whether the matching record's visibility word has both bit 15
// and bit 14 set.
//
//   uint32_t __thiscall CCheckVisible_OnCheckVisibleTo(void* this, void* msg);      // RET 4; EAX = 0 or 1 in full (`xor eax,eax` / `mov eax,1`)
//
//   if (!(AL of 0x0048E760(this, &index, [msg]))) return 0;          // RET 8; the original reuses its own stack-argument slot as the `index` out slot (a local here)
//   rec = this + index * 0x1B0 + 0x6BE;  key = [msg+4];
//   for (i = 0; i < 200; ++i)                                         // `cmp [ecx],edx ; jz` over this+0x7E + i*8 (unsigned `jc` loop)
//       if ([this + 0x7E + i * 8] == key) { w = word[rec + 0x20 + i * 2];  byte[msg+8] = (bit15(w) && bit14(w)) ? 1 : 0;  return 1; }
//   return 1;                                                         // no record: msg untouched
//
// Callee 0x0048E760 RET 8 (read from its asm), thiscall; only AL is tested, so the lab mock leaves junk in the upper bits. PS2 twin not matched.
// Verified in the function lab (tests/lab/CCheckVisible_OnCheckVisibleTo.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_OnCheckVisibleTo(void* self, void* /*edx*/, void* msg) {
    uint32_t index;
    const uint32_t r = h2::callThis<uint32_t>(0x0048E760, self, reinterpret_cast<uint32_t>(&index), h2::rd<uint32_t>(msg, 0));
    if ((r & 0xFFu) == 0u) return 0u;
    const uint32_t recOff = index * 0x1B0u + 0x6BEu;
    const uint32_t key = h2::rd<uint32_t>(msg, 4);
    for (uint32_t i = 0; i < 0xC8u; ++i) {
        if (h2::rd<uint32_t>(self, 0x7Eu + i * 8u) == key) {
            const uint32_t w = h2::rd<uint16_t>(self, recOff + 0x20u + i * 2u);
            h2::wr<uint8_t>(msg, 8, (((w >> 15) & 1u) != 0u && ((w >> 14) & 1u) != 0u) ? 1 : 0);
            return 1u;
        }
    }
    return 1u;
}

} // namespace h2::impl

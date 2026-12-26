// ZBoneModifyBase::AddFrame -- 0x006133E0 -- (zbonemodifybase.cpp) append a 5-dword frame record to the table of at most 4 records at this+0x0D; nothing happens when the table already holds 4.
//
//   void* __thiscall ZBoneModifyBase_AddFrame(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);     // RET 0x14
//
//   n = [this+0x5D] ;  if (n == 4) return ;                      // EAX NOT written on this path: the caller's EAX comes back (entryEax)
//   rec = this + 0x0D + 20 * n ;  [this+0x5D] = n + 1 ;           // the count is stored BEFORE the record words (record 4 would overlap the count, but n == 4 never gets here)
//   rec[+4] = a0 ; rec[+0] = a1 ; rec[+8] = a2 ; rec[+0xC] = a3 ; rec[+0x10] = a4 ;
//   return rec ;                                                  // EAX = the record address (`lea eax,[ecx+eax*4+0xD]`)
// The test is `n == 4` only (a count above 4 keeps appending); all fields are unaligned dwords.
// EAX AT THE RET: the record address, or entryEax when the table is full (the second parameter, `uint32_t entryEax`: the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/ZBoneModifyBase_AddFrame.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZBoneModifyBase_AddFrame(void* self, uint32_t entryEax, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x5D);
    if (n == 4u) return entryEax;
    uint8_t* const rec = static_cast<uint8_t*>(self) + n * 20u + 0x0Du;
    h2::wr<uint32_t>(self, 0x5D, n + 1u);
    h2::wr<uint32_t>(rec, 0x4, a0);
    h2::wr<uint32_t>(rec, 0x0, a1);
    h2::wr<uint32_t>(rec, 0x8, a2);
    h2::wr<uint32_t>(rec, 0xC, a3);
    h2::wr<uint32_t>(rec, 0x10, a4);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
}

} // namespace h2::impl

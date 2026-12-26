// ZDistCheck::Add -- 0x004884C0 -- append an entry to the table at this+4 (count at this+0x620) and reset the float at this+0x640 to 1.0f.
//
//   uint32_t __thiscall ZDistCheck_Add(ZDistCheck* this, uint32_t entry);   // RET 4 (caller 0x00488DD5: `push esi ; mov ecx,edi ; call`); EAX = the NEW count
//
//   n = [this+0x620] + 1 ;  [this+0x620] = n ;  [this+4 + 4*n] = entry ;  [this+0x640] = 0x3F800000 ;  return n ;
// No bounds check (like the original): the three stores are done in the original's order (the entry store can land on +0x620 or +0x640 for a corrupt count, and the order decides which
// value survives). EAX AT THE RET: `inc eax` result, i.e. the full new count (never a bool).
// Verified in the function lab (tests/lab/ZDistCheck_Add.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZDistCheck_Add(void* self, void* /*edx*/, uint32_t entry) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x620) + 1u;
    h2::wr<uint32_t>(self, 0x620, n);
    h2::wr<uint32_t>(self, static_cast<uintptr_t>(n * 4u + 4u), entry);
    h2::wr<uint32_t>(self, 0x640, 0x3F800000u);
    return n;
}

} // namespace h2::impl

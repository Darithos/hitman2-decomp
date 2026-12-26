// FUN_005c1bc0 -- 0x005C1BC0 -- pool iterator "next with index": like FUN_005c1ba0 but also stores the slot INDEX through an output pointer (0xFFFFFFFF at the end).
//
//   uint32_t __thiscall FUN_005c1bc0(void* this, uint32_t* outIndex);   // RET 4 (callers FUN_005C7360 0x005C73CC, Move 0x005C7D55: `push out; mov ecx,..; call`); EAX = result (all of EAX)
//
//   fields: [+0x00] base, [+0x04] pointer to a u16 index table, [+0x08] end position, [+0x0C] stride, [+0x10] current position
//   pos = [+0x10] ;
//   if (pos == [+0x08]) { *outIndex = 0xFFFFFFFF ; return 0 ; }              // `xor eax,eax`
//   *outIndex = (u16)table[pos] ; [+0x10] += 1 ;                              // `inc dword ptr [ecx+0x10]` (read-modify-write AFTER the store: outIndex may alias this)
//   return [+0x0C] * *outIndex + [+0x00] ;                                    // IMUL re-reads *outIndex from memory, 32-bit wrap
//
// Every field read after the store is a fresh read (the original re-reads [ecx+0x10], [ecx+0xC], [edx], [ecx]); a lab case aliases outIndex with this.
// Verified in the function lab (tests/lab/FUN_005c1bc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c1bc0(void* self, void* /*edx*/, void* outIndex) {
    const uint32_t pos = h2::rd<uint32_t>(self, 0x10);
    if (pos == h2::rd<uint32_t>(self, 0x08)) {
        h2::wr<uint32_t>(outIndex, 0, 0xFFFFFFFFu);
        return 0u;
    }
    const void* const table = h2::rdp(self, 0x04);
    const uint32_t idx = h2::rd<uint16_t>(table, static_cast<uintptr_t>(pos) * 2u);
    h2::wr<uint32_t>(outIndex, 0, idx);
    h2::wr<uint32_t>(self, 0x10, h2::rd<uint32_t>(self, 0x10) + 1u);
    const uint32_t stride = h2::rd<uint32_t>(self, 0x0C);
    return stride * h2::rd<uint32_t>(outIndex, 0) + h2::rd<uint32_t>(self, 0x00);
}

} // namespace h2::impl

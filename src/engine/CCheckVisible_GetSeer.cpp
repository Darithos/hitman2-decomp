// CCheckVisible_GetSeer -- 0x0048E760 -- find the seer slot whose id equals `key`: search the 200 seer records (stride 0x1B0, first dword at this+0x6BE) for the first one equal
// to the key, store its index in *out and return 1; return 0 when none matches (*out untouched).
//
//   uint32_t __thiscall CCheckVisible_GetSeer(void* this, uint32_t* out, uint32_t key);   // RET 8; EAX = 0 or 1 in full (EAX = index or 200 at the exit, then `mov al,1` / `xor al,al`:
//                                                                                          // the index is < 200, 200 = 0xC8, so bits 8..31 are 0 on both paths)
//
//   for (i = 0; i < 200; ++i) if ([this + 0x6BE + i * 0x1B0] == key) { *out = i; return 1; }      // unsigned `jc` loop, 0xC8 = 200 iterations at most
//   return 0;
//
// Callers (CCheckVisible_DelSeer 0x0048E7A0, 0x0048E600) pass the out pointer first and the key second; the original begins with `lea esp,[esp]` (alignment filler, executed).
// No direct caller of its own is needed for the convention: `add ecx,0x6be` reads ECX first, two stack arguments, `ret 8`.
// Verified in the function lab (tests/lab/CCheckVisible_GetSeer.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_GetSeer(void* self, void* /*edx*/, uint32_t* out, uint32_t key) {
    for (uint32_t i = 0; i < 0xC8u; ++i) {
        if (h2::rd<uint32_t>(self, 0x6BEu + i * 0x1B0u) == key) {
            *out = i;
            return 1u;
        }
    }
    return 0u;
}

} // namespace h2::impl

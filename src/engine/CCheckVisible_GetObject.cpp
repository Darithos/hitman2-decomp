// CCheckVisible_GetObject -- 0x0048E880 -- find the object slot whose id equals `key`: search the 200 object records (stride 8, first dword at this+0x7E) for the first one equal
// to the key, store its index in *out and return 1; return 0 when none matches (*out untouched).
//
//   uint32_t __thiscall CCheckVisible_GetObject(void* this, uint32_t* out, uint32_t key);   // RET 8; EAX = 0 or 1 in full (EAX = index or 200 at the exit, then `mov al,1` / `xor al,al`:
//                                                                                            // the index is < 200, 200 = 0xC8, so bits 8..31 are 0 on both paths)
//
//   for (i = 0; i < 200; ++i) if ([this + 0x7E + i * 8] == key) { *out = i; return 1; }       // unsigned `jc` loop
//   return 0;
//
// Same shape as CCheckVisible_GetSeer (0x0048E760); the original begins its loop with `lea esp,[esp]` (alignment filler, executed). Convention from the asm: `add ecx,0x7e` reads ECX
// first, two stack arguments, `ret 8`.
// Verified in the function lab (tests/lab/CCheckVisible_GetObject.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_GetObject(void* self, void* /*edx*/, uint32_t* out, uint32_t key) {
    for (uint32_t i = 0; i < 0xC8u; ++i) {
        if (h2::rd<uint32_t>(self, 0x7Eu + i * 8u) == key) {
            *out = i;
            return 1u;
        }
    }
    return 0u;
}

} // namespace h2::impl

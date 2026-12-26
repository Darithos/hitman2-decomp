// FUN_005ca370 -- 0x005CA370 -- vtable entry 0x0065F66C (table starting at 0x0065F640): table lookup: [ [a+0x80] + b*4 + 4 + [this+0xC] ] + [this+0xC].
//
//   uint32_t __thiscall FUN_005ca370(void* this, void* a, uint32_t b);   // RET 8 (only referenced from the vtable at 0x0065F66C: no direct caller); ECX read
//
//   off = [this+0xC] ; return *(uint32_t*)( [a+0x80] + b*4 + 4 + off ) + off ;     // unaligned dword read
// EAX AT THE RET: the sum, in full.
// Verified in the function lab (tests/lab/FUN_005ca370.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca370(void* self, void* /*edx*/, void* a, uint32_t b) {
    const uint32_t tbl = h2::rd<uint32_t>(a, 0x80);
    const uint32_t off = h2::rd<uint32_t>(self, 0xC);
    const uint32_t addr = tbl + b * 4u + 4u + off;
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(addr)), 0) + off;
}

} // namespace h2::impl

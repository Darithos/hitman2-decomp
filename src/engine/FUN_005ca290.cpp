// FUN_005ca290 -- 0x005CA290 -- vtable entry 0x0065F664 (table starting at 0x0065F640): read a dword out of a data block of `a`: [ [a+0x80] + [this+0xC] ].
//
//   uint32_t __thiscall FUN_005ca290(void* this, void* a);   // RET 4 (only referenced from the vtable at 0x0065F664: no direct caller); ECX read
//
//   return *(uint32_t*)( [a+0x80] + [this+0xC] ) ;           // unaligned dword read
// EAX AT THE RET: the loaded dword, in full.
// Verified in the function lab (tests/lab/FUN_005ca290.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca290(void* self, void* /*edx*/, void* a) {
    const uint32_t base = h2::rd<uint32_t>(a, 0x80);
    const uint32_t off = h2::rd<uint32_t>(self, 0xC);
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(base + off)), 0);
}

} // namespace h2::impl

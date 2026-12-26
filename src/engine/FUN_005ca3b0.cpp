// FUN_005ca3b0 -- 0x005CA3B0 -- vtable entry 0x0065F67C (table starting at 0x0065F640): byte at [this+8] + [a], returned in AL (bits 8..31 = the base pointer's).
//
//   uint32_t __thiscall FUN_005ca3b0(void* this, uint32_t* a);   // RET 4 (only referenced from the vtable at 0x0065F67C: no direct caller); ECX read
//
//   base = [this+8] ; idx = [a] ; return (base & 0xFFFFFF00) | (uint8_t)[base + idx] ;
// EAX AT THE RET: `mov eax,[ecx+8]` loads all of EAX, then `mov al,[eax+edx]` replaces only AL: the upper 24 bits are those of the base pointer [this+8].
// Verified in the function lab (tests/lab/FUN_005ca3b0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca3b0(void* self, void* /*edx*/, void* a) {
    const uint32_t base = h2::rd<uint32_t>(self, 8);
    const uint32_t idx = h2::rd<uint32_t>(a, 0);
    const uint8_t b = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(base + idx)), 0);
    return (base & 0xFFFFFF00u) | b;
}

} // namespace h2::impl

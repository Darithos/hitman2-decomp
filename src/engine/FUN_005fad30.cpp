// FUN_005fad30 -- 0x005FAD30 -- vtable slot 3 of the class with vtable 0x00662264 (0x00662270): test-and-clear the flag byte at +0x11, gated by +0x4B / +0x47.
//
//   uint32_t __thiscall FUN_005fad30(void* this);                    // plain RET, no stack argument (vtable-only); EAX = ([this+0x4B] & 0xFFFFFF00) | b, b = 0 or 1
//
//   v = [this+0x4B] ;                                               // dword, loaded into EAX first
//   if (v != 0 && [this+0x47] == 0) return b = 0 ;                  // byte
//   if ([this+0x11] == 0) return b = 0 ;                            // byte
//   [this+0x11] = 0 ; return b = 1 ;
//
// EAX AT THE RET: only AL is written afterwards (`mov al,..` / `xor al,al`), so bits 8..31 are those of the dword loaded first ([this+0x4B]) on EVERY path; the byte tests read [this+0x47] and
// [this+0x11] into AL, which is then overwritten with the result.
// Verified in the function lab (tests/lab/FUN_005fad30.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fad30(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x4B);
    const uint32_t hi = v & 0xFFFFFF00u;
    if (v != 0u && h2::rd<uint8_t>(self, 0x47) == 0u) return hi;
    if (h2::rd<uint8_t>(self, 0x11) == 0u) return hi;
    h2::wr<uint8_t>(self, 0x11, 0u);
    return hi | 1u;
}

} // namespace h2::impl

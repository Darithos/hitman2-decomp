// FUN_0040efc0 -- 0x0040EFC0 -- vtable method: ask slot 8 (0x0040EF30, a file-time query) for an 8-byte value and return it as a 64-bit result (0 when the query failed).
//
//   uint64_t __thiscall FUN_0040efc0(void* this, uint32_t a1, uint32_t a2);     // RET 8: two stack arguments; the 64-bit result is returned in EDX:EAX (EAX = low dword, EDX = high dword)
//
//   uint32_t out[2];                                                 // `sub esp,8`: the slot-8 callee writes an 8-byte FILETIME through the pointer (the whole region)
//   ok = this.vf8(a1, out, a2);                                      // call [vt+0x20], ECX = this, 3 stack arguments pushed a2, &out, a1 (target 0x0040EF30, RET 0xC); only AL is tested
//   if (ok & 0xFF) return out;                                       // EAX = out[0], EDX = out[1]
//   return 0;                                                        // EAX = EDX = 0 (`xor eax,eax ; xor edx,edx`)
//
// EAX/EDX AT THE RET: both are written on both paths (mov/mov or xor/xor), so the result is the full 64-bit pair; callers may read EDX. The hook stub / generator must hand EDX back.
// The slot-8 call's own EAX is overwritten on both paths, so the callee-EAX rule does not apply. Only a data reference (0x0063BA64): vtable slot 9 of the class at 0x0063BA40.
// Verified in the function lab (tests/lab/FUN_0040efc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint64_t __fastcall FUN_0040efc0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t out[2];
    if ((h2::vcall<uint32_t>(self, 8, a1, &out[0], a2) & 0xFFu) != 0u)
        return (static_cast<uint64_t>(out[1]) << 32) | out[0];
    return 0u;
}

} // namespace h2::impl

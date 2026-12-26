// FUN_00429590 -- 0x00429590 -- geombuffer.cpp (module guess): slot 22 of the vtable 0x0063F598 (stored by the constructor at 0x004259E0 / 0x00425C02): the 1-based index of a
// 32-byte record pointer inside the array whose base is the unaligned dword at this+0x51; 0 for a null pointer.
//
//   uint32_t __thiscall FUN_00429590(void* this, uint32_t rec);          // RET 4; ECX read only on the non-null path
//
//   if (rec == 0) return 0 ;                       // `xor ax,ax` with EAX = rec = 0: all of EAX is 0
//   return ((int32_t)(rec - *(uint32_t*)(this+0x51)) >> 5) + 1 ;   // SAR: arithmetic shift
// Convention from the bytes: one stack argument and RET 4; ECX is read (`sub eax,[ecx+0x51]`) and never written: __thiscall (vtable slot only, no direct caller).
// EAX: written in full on both paths (the 16-bit `xor ax,ax` runs only when EAX is already 0).
// Verified in the function lab (tests/lab/FUN_00429590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429590(void* self, void* /*edx*/, uint32_t rec) {
    if (rec == 0u) return 0u;
    const int32_t d = static_cast<int32_t>(rec - h2::rd<uint32_t>(self, 0x51));
    return static_cast<uint32_t>(d >> 5) + 1u;
}

} // namespace h2::impl

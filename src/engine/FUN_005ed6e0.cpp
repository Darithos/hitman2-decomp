// FUN_005ed6e0 -- 0x005ED6E0 -- base-class destructor body of the class whose vtable is 0x006616D0: `mov dword ptr [ecx],0x006616D0 ; ret`.
//
//   uint32_t __thiscall FUN_005ed6e0(void* this);       // plain RET, no stack argument; ECX = this (written through, never read); EAX is NOT written: the caller's EAX comes back
//
//   [this+0] = 0x006616D0;                              // the vtable pointer of the base class
//   return entryEax;                                    // EAX untouched: `entryEax` (the hook stub copies the caller's EAX into EDX)
//
// Callers: the two exception-unwind funclets Unwind@00639990 / Unwind@006399B0 (`mov ecx,[ebp-0x10] ; jmp 0x005ED6E0`, a tail jump with ECX = the object); their EAX is unused.
// Verified in the function lab (tests/lab/FUN_005ed6e0.cpp; EaxThunk, full EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ed6e0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x006616D0u);
    return entryEax;
}

} // namespace h2::impl

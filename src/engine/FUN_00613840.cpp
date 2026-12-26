// FUN_00613840 -- 0x00613840 -- (zbonemodifybase.cpp) the "active" flag of the ragdoll held at this+0x264: byte [ragdoll+0x15], or 0 when there is none.
//
//   uint32_t __thiscall FUN_00613840(void* this);      // plain RET, no stack argument, ECX read
//
//   p = [this+0x264] ;  if (p == 0) return 0 ;  return (p & 0xFFFFFF00) | *(uint8_t*)(p + 0x15) ;
// EAX AT THE RET (the quirk): `mov eax,[ecx+0x264]` loads the POINTER into EAX and `mov al,[eax+0x15]` replaces only its low byte, so the upper 24 bits of the result are the pointer's
// (a caller that tests the whole EAX sees them); on the null path `xor al,al` leaves EAX = 0. Every path writes EAX before it is read, so no entryEax.
// Verified in the function lab (tests/lab/FUN_00613840.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00613840(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x264);
    if (p == 0) return 0u;
    return (p & 0xFFFFFF00u) | h2::rd<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0x15);
}

} // namespace h2::impl

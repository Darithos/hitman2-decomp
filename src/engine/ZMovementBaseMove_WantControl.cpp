// ZMovementBaseMove::WantControl -- 0x00458820 -- does the actor (this+4) have one of the state bits 0x63 set in its byte at +0x440? (the three float* arguments are unused)
//
//   uint32_t __thiscall ZMovementBaseMove_WantControl(void* this, const float* a, const float* b, const float* c);   // RET 0xC (vtable-only: 0x006466F4, no direct caller)
//
//   actor = [this+4] ;  return (actor & 0xFFFFFF00) | (([actor+0x440] & 0x63) != 0) ;
//
// EAX AT THE RET: `mov eax,[ecx+4]` loads the actor pointer and `setnz al` replaces only AL, so bits 8..31 of EAX are the actor pointer's. Not entryEax (EAX is overwritten first).
// Verified in the function lab (tests/lab/ZMovementBaseMove_WantControl.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZMovementBaseMove_WantControl(void* self, void* /*edx*/, const float* /*a*/, const float* /*b*/, const float* /*c*/) {
    const uint32_t actor = h2::rd<uint32_t>(self, 4);
    const uint8_t flags = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(actor)), 0x440);
    return (actor & 0xFFFFFF00u) | ((flags & 0x63u) != 0u ? 1u : 0u);
}

} // namespace h2::impl

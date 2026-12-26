// ZActor::SMoveSet::GetMove -- 0x00463580 -- return a pointer to move entry `idx` of the set (8-byte entries starting at this+4), or null when the entry's first dword is 0.
// Callers: GetActiveMove 0x00469AB7 and ReplaceMove 0x00469B01: `mov ecx,[..] ; push edi ; call` (EAX is used as the entry pointer).
//
//   void* __thiscall ZActor_SMoveSet_GetMove(void* this, uint32_t idx);     // RET 4; EAX = p or 0, all of EAX
//
//   p = this + idx*8 + 4;  return ([p] != 0) ? p : 0;           // `lea ecx,[ecx+eax*8+4] ; mov eax,[ecx] ; neg eax ; sbb eax,eax ; and eax,ecx`
//
// EAX is a full pointer or 0 (the mask is -1 or 0). The index is unsigned and wraps like the 32-bit address arithmetic of the original.
// Verified in the function lab (tests/lab/ZActor_SMoveSet_GetMove.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_SMoveSet_GetMove(void* self, void* /*edx*/, uint32_t idx) {
    const uint32_t p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + idx * 8u + 4u;
    const uint32_t first = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
    return (first != 0u) ? p : 0u;
}

} // namespace h2::impl

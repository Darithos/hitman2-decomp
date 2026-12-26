// ZRagdollContainer::DeactivateRagdoll -- 0x006132E0 -- (zbonemodifybase.cpp) deactivate one ragdoll entry given by pointer: the "current" one gets its flag byte cleared, an element of the
// table gets its slot cleared. Entries are 0x1DF (479) bytes apart, starting at this->0x20.
//
//   uint32_t __thiscall ZRagdollContainer_DeactivateRagdoll(void* this, uint32_t entry);     // RET 4; EAX = entry on the first path, else the sign bit (0 / 1) of the index quotient
//
//   cur = [this+0x24] ;
//   if (entry == cur) { *(uint8_t*)(cur + 0x15) = 0 ; return entry ; }
//   q = (int32)(((int64)0x4468C067 * (int32)(entry - [this+0x20])) >> 32) >> 7 ;       // one-operand IMUL (EDX:EAX = EAX * EDX), SAR 7: (entry - base) / 479 for the valid range
//   s = (uint32)q >> 31 ;  idx = q + s ;                                               // round toward zero
//   if (idx >= 0 && idx < (int32)[this+0x1C]) ((uint32*)[this+0x28])[idx] = 0 ;       // `js` / `jge` are signed tests on the ADD result and on the compare with the count
//   return s ;                                                                         // EAX = `shr eax,31` of the quotient: written on every path of the table branch
// EAX AT THE RET: all of EAX is written on both paths (`mov eax,[esp+4]`, resp. `mov eax,edx ; shr eax,31`).
// Verified in the function lab (tests/lab/ZRagdollContainer_DeactivateRagdoll.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZRagdollContainer_DeactivateRagdoll(void* self, void* /*edx*/, uint32_t entry) {
    const uint32_t cur = h2::rd<uint32_t>(self, 0x24);
    if (entry == cur) {
        h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cur)), 0x15, 0u);
        return entry;
    }
    const int32_t diff = static_cast<int32_t>(entry - h2::rd<uint32_t>(self, 0x20));
    const int32_t hi = static_cast<int32_t>((static_cast<int64_t>(0x4468C067) * static_cast<int64_t>(diff)) >> 32);
    const int32_t q = hi >> 7;
    const uint32_t s = static_cast<uint32_t>(q) >> 31;
    const int32_t idx = static_cast<int32_t>(static_cast<uint32_t>(q) + s);
    if (idx >= 0 && idx < h2::rd<int32_t>(self, 0x1C)) {
        h2::wr<uint32_t>(h2::rdp(self, 0x28), static_cast<uintptr_t>(static_cast<uint32_t>(idx)) * 4u, 0u);
    }
    return s;
}

} // namespace h2::impl

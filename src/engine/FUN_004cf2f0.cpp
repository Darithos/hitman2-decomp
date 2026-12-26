// FUN_004cf2f0 -- 0x004CF2F0 -- "is this the same door as `other`": ask 0x004CED40(this, 0) for a door pointer; true when there is none, or when `other` is non-null and holds the same pointer at +8.
//
//   uint32_t __thiscall FUN_004cf2f0(void* this, void* other);          // RET 4; EAX = (r & 0xFFFFFF00) | AL, r = the result of 0x004CED40 (only AL is written)
//
//   r = 0x004CED40(this, 0);               // __thiscall, RET 4; SEH function, returns a pointer or 0; writes all of EAX on every path (xor eax,eax / mov eax,esi)
//   if (r == 0) return 1;                  // `jz ret1`: EAX = 0 then `mov al,1`
//   if (other != 0 && r == *(uint32_t*)(other + 8)) -> AL = 1;     // `cmp eax,[ecx+8] ; jz ret1`
//   else AL = 0                            // other == null, or different: `xor al,al`
//   return (r & 0xFFFFFF00) | AL;
//
// Verified in the function lab (tests/lab/FUN_004cf2f0.cpp), full EAX compared (the callee result is scripted so that it is 0, equal to [other+8], or different). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004cf2f0(void* self, void* /*edx*/, uint32_t other) {
    const uint32_t r = h2::callThis<uint32_t>(0x004CED40, self, 0u);
    if (r == 0u) return 1u;
    if (other != 0u && r == h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(other)), 8)) return (r & 0xFFFFFF00u) | 1u;
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl

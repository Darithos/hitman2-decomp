// FUN_005fb090 -- 0x005FB090 -- slot 2 (0x006617E4) of the class with vtable 0x006617DC: if the event at +0x286 is NOT signalled (FUN_005fb190 returns false in AL), run FUN_005fafa0.
//
//   uint32_t __thiscall FUN_005fb090(void* this);                    // plain RET, no stack argument (vtable-only); EAX = the callee's EAX on both paths
//
//   r = 0x005FB190(this) ;               // __thiscall, plain RET; returns with all of EAX written (`neg eax ; sbb al,al ; inc al`)
//   if ((r & 0xFF) != 0) return r ;      // `jnz` -> `pop esi ; ret`: EAX = r
//   return 0x005FAFA0(this) ;            // `mov ecx,esi ; pop esi ; jmp 0x005FAFA0`: a tail jump to a __thiscall (plain RET, 148 bytes) that writes EAX (`mov eax,[esi+0x17D]`) on every path
//
// Callee-EAX (R1): both callees write all of EAX on every path (read from their asm), so plain calls return the exact EAX.
// Verified in the function lab (tests/lab/FUN_005fb090.cpp: both callees mocked at their sites, the tail jump included). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb090(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x005FB190, self);
    if ((r & 0xFFu) == 0u) return h2::callThis<uint32_t>(0x005FAFA0, self);
    return r;
}

} // namespace h2::impl

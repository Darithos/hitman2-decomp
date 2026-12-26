// FUN_005e8c50 -- 0x005E8C50 -- SDL engine: is the position `a` inside the chain of segments (node+0x48 .. node+0x48 + length(node+0x58)) starting at this (linked by +0x98)?
//
//   bool-ish (AL) __thiscall FUN_005e8c50(void* this, uint32_t a);      // RET 4; callers 0x005E8777, 0x005E883C (FUN_005E86C0, result tested as AL)
//
//   for (node = this; node; node = [node+0x98]) {                      // unsigned compares
//       start = [node+0x48] ;
//       if (!(start > a)) { eax = 0x005E7A90(node+0x58) + start ; if (eax > a) return AL = 1 ; }     // `lea ecx,[edx+0x58] ; call ; add eax,esi ; cmp eax,edi ; ja`
//   }
//   return AL = 0 ;
// EAX AT THE RET: ONLY AL is written (`mov al,1` / `xor al,al`), so bits 8..31 are whatever EAX held: the LAST `add eax,esi` (the sum of the latest segment tested) or, when no
// segment was tested (every start > a, or no node), the CALLER's EAX: `entryEax` (the hook stub passes it in EDX). 0x005E7A90 (`mov eax,[ecx+8] ; sub eax,[ecx+4] ; ret`) writes all of EAX.
// Verified in the function lab (tests/lab/FUN_005e8c50.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e8c50(void* self, uint32_t entryEax, uint32_t a) {
    uint32_t eax = entryEax;
    const void* node = self;
    for (;;) {
        const uint32_t start = h2::rd<uint32_t>(node, 0x48);
        if (!(start > a)) {
            eax = h2::callThis<uint32_t>(0x005E7A90, static_cast<const uint8_t*>(node) + 0x58) + start;
            if (eax > a) return (eax & 0xFFFFFF00u) | 1u;
        }
        node = h2::rdp(node, 0x98);
        if (!node) return eax & 0xFFFFFF00u;
    }
}

} // namespace h2::impl

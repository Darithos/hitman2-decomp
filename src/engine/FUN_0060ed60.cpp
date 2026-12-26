// FUN_0060ed60 -- 0x0060ED60 -- ZCollisionBox: if the enable byte this+0x98 is set, run three helpers on (a1, a2) and return the second one's AL; else return AL = 0.
//
//   uint32_t __thiscall FUN_0060ed60(void* this, void* a1, void* a2);    // RET 8; EAX: see below
//
//   if ([this+0x98] == 0) return (entryEax & 0xFFFFFF00);                                  // `xor al,al`: only AL written
//   0x00612570(this, a1);                  // __thiscall, RET 4 (result overwritten: EAX is reloaded from the stack right after)
//   r2 = 0x0060EDA0(this, a1, a2);         // __thiscall, RET 8; the code keeps only its AL in BL
//   r3 = 0x006124D0(this, a1);             // __thiscall, RET 4; writes all of EAX on its only path (`mov eax,ecx` first, no other EAX write before RET)
//   return (r3 & 0xFFFFFF00) | (r2 & 0xFF);   // `mov al,bl` after the last call: the upper 24 bits are r3's
//
// EAX AT THE RET: early path = (caller EAX & 0xFFFFFF00) | 0 -> `entryEax` (the hook stub passes the caller's EAX in EDX); main path = r3's upper bits + AL of r2.
// Callee-EAX: 0x006124D0 sets EAX = ECX at its first instruction and no later instruction writes EAX before its RET: no preload thunk needed; 0x0060EDA0 only contributes AL,
// which it writes on both of its returns (`mov al,1` / `xor al,al`).
// Verified in the function lab (tests/lab/FUN_0060ed60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0060ed60(void* self, uint32_t entryEax, void* a1, void* a2) {
    if (h2::rd<uint8_t>(self, 0x98) == 0) return entryEax & 0xFFFFFF00u;
    h2::callThis<uint32_t>(0x00612570, self, a1);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0060EDA0, self, a1, a2);
    const uint32_t r3 = h2::callThis<uint32_t>(0x006124D0, self, a1);
    return (r3 & 0xFFFFFF00u) | (r2 & 0xFFu);
}

} // namespace h2::impl

// CWeaponAmmo_Init -- 0x005606C0 -- thin wrapper (weaponammo.cpp; referenced only from a vtable slot, 0x0065D2E0): forward the SECOND stack argument to 0x005606D0.
//
//   uint32_t __thiscall CWeaponAmmo_Init(void* this, uint32_t a0 /*unused*/, uint32_t a1);   // RET 8; EAX = the result of 0x005606D0 (all of EAX)
//
//   mov eax,[esp+8] ; push eax ; call 0x005606D0 ; ret 8      // ECX (this) is untouched and goes straight into the callee
//
// 0x005606D0 is __thiscall with one stack argument (RET 4, reads ECX first, its deepest stack read is the argument). It ends in `call [ebx+0x60]` (a virtual call whose result stays in
// EAX) after a chain of calls that all write EAX, so EAX is the callee's own result and no entry-EAX preload is needed (callee-EAX rule: read in its asm; its first write of EAX is
// the result of a call at 0x005606DB).
// The first stack argument is never read. No direct caller (vtable slot only): the convention comes from the asm (`RET 8`, ECX goes into the callee unchanged).
// Verified in the function lab (tests/lab/CWeaponAmmo_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CWeaponAmmo_Init(void* self, void* /*edx*/, uint32_t /*a0*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x005606D0, self, a1);
}

} // namespace h2::impl

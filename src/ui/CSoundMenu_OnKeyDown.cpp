// CSoundMenu_OnKeyDown -- 0x005506E0 -- key handler of CSoundMenu (vtable slot 38 of the vtable 0x0065C3C8 that the constructor stores at 0x005520E1; no direct caller): key 0x105 first
// runs 0x00550200, then every key goes to the base handler 0x0054C6C0.
//
//   uint32_t __thiscall CSoundMenu_OnKeyDown(void* this, uint32_t key);    // RET 4 (`ret 0x4`, ECX = this); EAX = the result of 0x0054C6C0
//
//   if (key == 0x105) 0x00550200(this);          // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead (`call` with ESI still holding this)
//   return 0x0054C6C0(this, key);                // __thiscall, RET 4; `push edi ; mov ecx,esi ; call`
//
// Callee-EAX: 0x0054C6C0 starts `mov eax,[esp+4]`, so the EAX it was called with never reaches its ret: a plain call is exact (its own ret leaves AL = 0/1 and bits 8..31 from its
// own data, which the lab gets from the mock).
// Verified in the function lab (tests/lab/CSoundMenu_OnKeyDown.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CSoundMenu_OnKeyDown(void* self, void* /*edx*/, uint32_t key) {
    if (key == 0x105u) h2::callThis<uint32_t>(0x00550200, self);
    return h2::callThis<uint32_t>(0x0054C6C0, self, key);
}

} // namespace h2::impl

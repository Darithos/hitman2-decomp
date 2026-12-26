// FUN_00495ea0 -- 0x00495EA0 -- run 0x00493F70(this, a1); if it reports AL != 0, hand two fields of this to the object a1 (0x0042BDE0 with this+0x7A, 0x0042BE20 with this+0x96).
// Vtable-only (data reference 0x0064C394, no direct caller); ECX is read first.
//
//   uint32_t __thiscall FUN_00495ea0(void* this, void* a1);   // RET 4
//
//   r = 0x00493F70(this, a1);                       // __thiscall, RET 4, reads ECX first; ends in `mov al,1` on its only path (AL is always 1 with the real callee)
//   if (AL(r) == 0) return r;                       // EAX = the callee's EAX in full (nothing writes EAX between the call and the ret)
//   0x0042BDE0(a1, this + 0x7A);                    // __thiscall on a1 (ECX = a1), RET 4; the argument is the ADDRESS this+0x7A (`lea eax,[esi+0x7a]; push eax`); result dead
//   r2 = 0x0042BE20(a1, this + 0x96);               // __thiscall on a1, RET 4 (`add esi,0x96; push esi`)
//   return (r2 & 0xFFFFFF00) | 1;                   // `mov al,1`: the upper 24 bits of EAX are the last callee's EAX (0x0042BE20 ends in `mov eax,esi` = its ECX = a1)
//
// EAX: callee-EAX rule checked: 0x0042BDE0 / 0x0042BE20 write all of EAX (`mov eax,esi`) on their only path. 0x00493F70 writes only AL (`mov al,1`), so the `AL == 0` path (return r) is
// dead with the real callee (AL is always 1); the lab drives it with a mock. No entryEax: the live path's EAX does not depend on the entry EAX.
// Verified in the function lab (tests/lab/FUN_00495ea0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00495ea0(void* self, void* /*edx*/, void* a1) {
    const uint32_t r = h2::callThis<uint32_t>(0x00493F70, self, a1);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDE0, a1, static_cast<uint8_t*>(self) + 0x7A);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE20, a1, static_cast<uint8_t*>(self) + 0x96);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

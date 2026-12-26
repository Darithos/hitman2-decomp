// CEndCredits_OnWindowClose -- 0x00551400 -- window-close handler of CEndCredits (vtable slot 44 of the vtable 0x0065C548 that the constructor stores at 0x005521E1; no direct caller): tell
// the window object stored at this+0xA2 to take a flag (its virtual slot 48, argument 1), then forward both arguments to 0x0054C320 and return its result.
//
//   uint32_t __thiscall CEndCredits_OnWindowClose(void* this, uint32_t a1, uint32_t a2);    // RET 8; EAX = the result of 0x0054C320
//
//   win = [this + 0xA2];             // `mov ecx,[esi+0xa2] ; mov eax,[ecx]`
//   win->vf048(1);                   // `push 1 ; call [eax+0xc0]` (disp 0xC0 / 4 = 48), RET 4 in every known slot-48 target; its result is dead (EAX is overwritten below)
//   return 0x0054C320(this, a1, a2); // __thiscall, RET 8 (245 bytes); `mov ecx,[esp+0xc] ; mov edx,[esp+8] ; push ecx ; push edx ; mov ecx,esi ; call`, then `pop esi ; ret 8`
//
// Callee-EAX: 0x0054C320 starts `push ecx ; push ebx ; push esi ; mov esi,ecx ; fld [esi+0x76] ; push edi ; fstp [esp+0xc] ; mov eax,[esp+0xc]`, so the EAX it was called with
// (the slot-48 result) never reaches its ret: a plain call is exact, and the first call's result needs no preload.
// Verified in the function lab (tests/lab/CEndCredits_OnWindowClose.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CEndCredits_OnWindowClose(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const void* win = h2::rdp(self, 0xA2);
    h2::vcall<uint32_t>(win, 48, 1u);
    return h2::callThis<uint32_t>(0x0054C320, self, a1, a2);
}

} // namespace h2::impl

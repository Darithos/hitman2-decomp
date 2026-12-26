// FUN_00495ee0 -- 0x00495EE0 -- run 0x004FF520(this, a1); if it reports AL != 0, hand the dword at this+0x7A and the byte at this+0x96 to the object a1 (0x0042BDC0, 0x0042BE00).
// Vtable-only (data reference 0x0064C390, no direct caller); ECX is read first.
//
//   uint32_t __thiscall FUN_00495ee0(void* this, void* a1);   // RET 4
//
//   r = 0x004FF520(this, a1);                       // __thiscall, RET 4, reads ECX first; ends in `mov al,1` on its only path (AL is always 1 with the real callee)
//   if (AL(r) == 0) return r;                       // EAX = the callee's EAX in full
//   0x0042BDC0(a1, *(uint32_t*)(this + 0x7A));      // __thiscall on a1, RET 4; the argument is the VALUE of the (unaligned) dword: `push ecx ; mov ecx,[esi+0x7a] ; mov eax,esp ; mov [eax],ecx`; result dead
//   r2 = 0x0042BE00(a1, *(uint8_t*)(this + 0x96));  // __thiscall on a1, RET 4; the argument is the zero-extended byte (`xor edx,edx ; mov dl,[esi+0x96] ; push edx`)
//   return (r2 & 0xFFFFFF00) | 1;                   // `mov al,1`: the upper 24 bits are the last callee's EAX (0x0042BE00 ends in `mov eax,esi` = a1)
//
// Both fields are read AFTER the preceding call (this+0x7A after 0x004FF520, this+0x96 after 0x0042BDC0), in the original's order.
// EAX: callee-EAX rule checked: 0x0042BDC0 / 0x0042BE00 write all of EAX (`mov eax,esi`). 0x004FF520 writes only AL (`mov al,1`), its upper bits come from 0x0042BDC0's result (= its ECX), so
// the `AL == 0` path is dead with the real callee; the lab drives it with a mock. No entryEax: the live path's EAX does not depend on the entry EAX.
// Verified in the function lab (tests/lab/FUN_00495ee0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00495ee0(void* self, void* /*edx*/, void* a1) {
    const uint32_t r = h2::callThis<uint32_t>(0x004FF520, self, a1);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t v = h2::rd<uint32_t>(self, 0x7A);
    h2::callThis<uint32_t>(0x0042BDC0, a1, v);
    const uint32_t b = h2::rd<uint8_t>(self, 0x96);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE00, a1, b);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

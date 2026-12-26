// ZItemAmmo vtable slot 6 -- 0x00478400 -- load the item from a load-game stream: the ZItem base first, then (only when that reports success) the ammo count into +0x82.
//
//   uint32_t __thiscall ZItemAmmo_vf006(ZItemAmmo* this, ZLoadGame* stream);              // RET 4; see EAX below
//
// r = 0x00473660(this, stream);  if (AL(r) == 0) return r;        // EAX = the base result in full (its AL is 0, bits 8..31 are whatever the callee left)
// r2 = 0x0042BDE0(stream, this + 0x82);                           // ZLoadGame::operator>>(int*), __thiscall on the stream; reads 4 bytes into this+0x82
// return (r2 & 0xFFFFFF00) | 1;                                   // `mov al,1` sets only AL: bits 8..31 stay those of operator>>'s EAX (it returns `stream`)
// Verified in the function lab (tests/lab/ZItemAmmo_vf006.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemAmmo_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x00473660, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x82);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// ZItemAmmo vtable slot 5 -- 0x004783D0 -- save the item to a save-game stream: the ZItem base first, then (only when that reports success) the ammo count (+0x82).
//
//   uint32_t __thiscall ZItemAmmo_vf005(ZItemAmmo* this, ZSaveGame* stream);              // RET 4; see EAX below
//
// r = 0x004735F0(this, stream);  if (AL(r) == 0) return r;        // EAX = the base result in full (its AL is 0, bits 8..31 are whatever the callee left)
// r2 = 0x0042BDC0(stream, this->0x82);                            // ZSaveGame::operator<<(int), __thiscall on the stream; this->0x82 is read AFTER the base call
// return (r2 & 0xFFFFFF00) | 1;                                   // `mov al,1` sets only AL: bits 8..31 stay those of operator<<'s EAX (it returns `stream`)
// Verified in the function lab (tests/lab/ZItemAmmo_vf005.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemAmmo_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004735F0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x82));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

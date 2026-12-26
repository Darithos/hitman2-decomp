// ZSHAPE vtable slot 5 -- 0x0044F670 -- save to a save-game stream: the ZGEOM base first, then (only when that reports success) free the buffer at +0x1C,
// clear the pointer and write the int at +0x18.
//
//   uint32_t __thiscall ZSHAPE_vf005(ZSHAPE* this, ZSaveGame* stream);              // RET 4; see EAX below
//
// r = callThis(0x0043BBF0, this, stream);  if (AL(r) == 0) return r;     // EAX = the base result in full (its AL is 0, bits 8..31 are whatever the callee left)
// p = this->0x1C   (read AFTER the base call);  if (p != 0) callCdecl(0x004029D0, p);       // free-style, cdecl, one argument; result ignored
// v = this->0x18   (read AFTER that call);  this->0x1C = 0;
// r2 = callThis(0x0042BDC0, stream, v);                                   // ZSaveGame::operator<<(int), __thiscall on the stream
// return (r2 & 0xFFFFFF00) | 1;                                           // `mov al,1` sets only AL: bits 8..31 stay those of operator<<'s EAX
// Verified in the function lab (tests/lab/ZSHAPE_vf005.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHAPE_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t p = rd<uint32_t>(self, 0x1C);
    if (p != 0u) h2::callCdecl<uint32_t>(0x004029D0, p);
    const uint32_t v = rd<uint32_t>(self, 0x18);
    wr<uint32_t>(self, 0x1C, 0u);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

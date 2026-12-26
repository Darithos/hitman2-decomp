// ZLIGHT vtable slot 6 -- 0x00442B10 -- load the light from a save-game stream: base part (ZGEOM) first, then the dword at +0x18 (read straight into this+0x18).
//
//   uint32_t __thiscall ZLIGHT_vf006(ZLIGHT* this, ZLoadGame* stream);        // RET 4; success flag in AL, see "EAX" below
//
// r1 = 0x0043BC30(this, stream)               (ZGEOM_vf006 = base-class load, __thiscall, RET 4; it always writes all of EAX (first `mov eax,[esp+..]`) and ends in `mov al,1`)
// if (AL(r1) == 0) return r1;                 (early RET: EAX = r1 untouched, bits 8..31 are the callee's)
// r2 = 0x0042BDE0(stream, this + 0x18)        (ZLoadGame operator>>(int*), __thiscall on the STREAM, RET 4; it ends in `mov eax,esi` = it writes ALL of EAX, so a plain call is exact)
// AL = 1; return                              -> EAX = (r2 & 0xFFFFFF00) | 1: only AL is written, bits 8..31 stay whatever the LAST call (0x0042BDE0) left in EAX.
//
// The pointer passed is this+0x18 (the callee writes 4 bytes through it). EAX is built from r2 on purpose (not a bool, not 0/1).
// Verified in the function lab (tests/lab/ZLIGHT_vf006.cpp), full 32-bit EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIGHT_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x0043BC30, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)));
    if ((r1 & 0xFFu) == 0u) return r1;
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x18);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

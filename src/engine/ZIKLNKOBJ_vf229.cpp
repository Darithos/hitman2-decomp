// ZIKLNKOBJ::vf229 -- 0x004704F0 -- vf164(0x11).
//
//   uint32_t __thiscall ZIKLNKOBJ_vf229(ZIKLNKOBJ* this);                                                      // RET; EAX = the result of vf164 (full register)
//
// return this.vf164(0x11);
// EAX AT THE RET: `CALL [EAX+0x290]` is the last instruction before the RET, so the result of vf164 is the result of this function (it was declared void until 2026-10-11; callers
// that only return this function's EAX, and the ones that read it, got junk from a hooked version). The only implementation of slot 164 in every class that has it (0x0047D0C0)
// writes the whole of EAX on every path (OR EAX,-1 / MOV EAX,-1 / MOVZX EAX,AL) and never returns the EAX it was entered with, so a plain virtual call reproduces EAX exactly.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf229.cpp, full EAX compared). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf229(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 164, 0x11u);
}

} // namespace h2::impl

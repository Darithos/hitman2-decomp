// ZFRAME vtable slot 82 -- 0x004C1020 -- (re)initialise the frame: ZWINOBJ part (0x004B9850), virtual vf138 on this, rebuild the frame (0x004C1120), then flag-update the sub-object at +8.
//
//   uint32_t __thiscall ZFRAME_vf082(ZFRAME* this);                // plain RET; EAX = the result of the LAST call (0x005BBFA0)
//
// callThis(0x004B9850, this)                                       // ZWINOBJ_vf082, __thiscall, no stack args; result ignored (EAX is overwritten later)
// this.vf138()                                                     // `call [eax+0x228]`, vtable pointer read AFTER the previous call; no stack args, result ignored
// callThis(0x004C1120, this)                                       // __thiscall, no stack args; result ignored
// return callThis(0x005BBFA0, dword [this+8], 0x800000, 0)         // __thiscall, RET 8 (two stack dwords: in C order 0x800000 then 0); the pointer at +8 is read AFTER the previous calls
//
// Callee EAX audit (EAX of the original = EAX of 0x005BBFA0): every path of 0x005BBFA0 passes `mov eax,edi` at 0x005BBFFB before its RET 8, and nothing before that reads EAX
// (it only loads its stack arguments and ECX), so the caller's EAX never leaks into its result: a plain call returns exactly what the original returns, no entryEax /
// preload thunk is needed.
// Verified in the function lab (tests/lab/ZFRAME_vf082.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZFRAME_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004B9850, self);
    h2::vcall<uint32_t>(self, 0x228 / 4);
    h2::callThis<uint32_t>(0x004C1120, self);
    return h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 8), 0x00800000u, 0u);
}

} // namespace h2::impl

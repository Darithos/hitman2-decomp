// ZSNDOBJ vtable slot 10 -- 0x00454980 -- run the ZGEOM base step with the flag argument, then branch on the LOW BYTE of that argument: non-zero -> 0x00454880, zero -> 0x00454950.
//
//   uint32_t __thiscall ZSNDOBJ_vf010(ZSNDOBJ* this, uint32_t flag);        // RET 4; EAX = the result of the last call (0x00454880 or 0x00454950)
//
// 1. callThis(0x0043B930, this, flag)       (ZGEOM_vf010, RET 4; the full dword is pushed (the callee reads a byte of it); result ignored: both final callees write EAX first)
// 2. if ((flag & 0xFF) != 0)                (`test bl,bl`: only the low byte; bits 8..31 of the argument are not looked at)
//        return callThis(0x00454880, this)  (__thiscall, no stack args, plain RET; its first instruction group writes EAX (`mov eax,[esi+8]`), so it never returns the caller's EAX)
//    else return callThis(0x00454950, this)  (__thiscall, no stack args, plain RET; starts with `mov eax,[0x6A8C64]`, same)
// The original leaves the callee's EAX in EAX (callers may read it): returned as a plain uint32_t.
// Verified in the function lab (tests/lab/ZSNDOBJ_vf010.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSNDOBJ_vf010(void* self, void* /*edx*/, uint32_t flag) {
    h2::callThis<uint32_t>(0x0043B930, self, flag);
    if ((flag & 0xFFu) != 0) return h2::callThis<uint32_t>(0x00454880, self);
    return h2::callThis<uint32_t>(0x00454950, self);
}

} // namespace h2::impl

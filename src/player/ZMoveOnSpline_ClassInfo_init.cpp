// ZMoveOnSpline_ClassInfo_init -- 0x00591E00 -- registers the runtime class info (ZMoveOnSpline) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006B661C.
//
//   uint32_t __cdecl ZMoveOnSpline_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006B661C, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00696388 ("ZMoveOnSpline") a2=0x1A3 a3=0x00684BE4 ("ZGROUP") a4=0x00100BBD a5=0 a6=0 a7=0x005935C0 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZMoveOnSpline_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006B661C),
                                  0x00696388u, 0x1A3u, 0x00684BE4u, 0x00100BBDu, 0u, 0u, 0x005935C0u);
}

} // namespace h2::impl

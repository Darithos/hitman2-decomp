// ZGEOM_ClassInfo_init -- 0x0043B8E0 -- registers the runtime class info (ZGEOM) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AAEF4.
//
//   uint32_t __cdecl ZGEOM_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006AAEF4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00684D44 ("ZGEOM") a2=0x18 a3=0 a4=0 a5=0 a6=0 a7=0     (no base class name, no create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZGEOM_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AAEF4),
                                  0x00684D44u, 0x18u, 0u, 0u, 0u, 0u, 0u);
}

} // namespace h2::impl

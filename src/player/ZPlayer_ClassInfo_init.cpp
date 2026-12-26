// ZPlayer_ClassInfo_init -- 0x0045B200 -- registers the runtime class info (ZPlayer) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AB5E0.
//
//   uint32_t __cdecl ZPlayer_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006AB5E0, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x006860A4 ("ZPlayer") a2=0xB61 a3=0x006860AC ("ZLNKWHANDS") a4=0x80200014 a5=0 a6=0 a7=0     (no create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZPlayer_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB5E0),
                                  0x006860A4u, 0xB61u, 0x006860ACu, 0x80200014u, 0u, 0u, 0u);
}

} // namespace h2::impl

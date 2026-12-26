// ZWaypointAlarm_ClassInfo_init -- 0x0050E800 -- registers the runtime class info (ZWaypointAlarm) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AFC44.
//
//   uint32_t __cdecl ZWaypointAlarm_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006AFC44, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068E3C4 (class name)  a2=0x21 (object size)  a3=0x00684B2C (parent class name)  a4=0x00200425 (flags)  a5=0  a6=0  a7=0x00510620 (create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZWaypointAlarm_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointAlarm_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AFC44),
                                  0x0068E3C4u, 0x21u, 0x00684B2Cu, 0x00200425u, 0u, 0u, 0x00510620u);
}

} // namespace h2::impl

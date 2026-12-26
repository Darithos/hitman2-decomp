// ZVehicle_ClassInfo_init -- 0x00595040 -- registers the runtime class info (ZVehicle) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006B6650.
//
//   uint32_t __cdecl ZVehicle_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (0x0042CE60 ends with `mov eax,ecx`, it
// returns its `this`; the function is NOT void).
//
// callThis(0x0042CE60, 0x006B6650, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x006962B4 ("ZVehicle") a2=0x32E a3=0x00696388 ("ZMoveOnSpline", the base class) a4=0x00100BBE a5=0 a6=0 a7=0x00596800 (ZVehicle_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZVehicle_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZVehicle_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006B6650),
                                  0x006962B4u, 0x32Eu, 0x00696388u, 0x00100BBEu, 0u, 0u, 0x00596800u);
}

} // namespace h2::impl

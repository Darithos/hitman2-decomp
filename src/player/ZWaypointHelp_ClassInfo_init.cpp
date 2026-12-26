// ZWaypointHelp_ClassInfo_init -- 0x0050E740 -- startup function that fills in the static ZWaypointHelp ClassInfo object (0x006AFCA4).
//
//   uint32_t __cdecl ZWaypointHelp_ClassInfo_init(void);           // no this, no arguments, plain RET; ECX/EDX at entry are not used (the original overwrites ECX)
//
// It only forwards to the ClassInfo constructor 0x0042CE60 (__thiscall, ECX = the ClassInfo object, 7 stack args, RET 28), in C argument order (the original pushes them reversed):
//   a1 = 0x0068E3A4 (name "ZWaypointHelp")  a2 = 0x18 (object size)  a3 = 0x00684B2C (parent name "ZSTDOBJ")  a4 = 0x00200421  a5 = 0  a6 = 0  a7 = 0x005104C0 (create function)
// EAX at the RET is the result of that constructor call (the original leaves it untouched), so it is returned here: the function is NOT void.
// Written as a __fastcall with two dummy register parameters so it fits the hook stub; the original reads neither.
// Nothing else is read or written. Verified in the function lab (tests/lab/ZWaypointHelp_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWaypointHelp_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006AFCA4u),
                                  0x0068E3A4u, 0x18u, 0x00684B2Cu, 0x00200421u, 0u, 0u, 0x005104C0u);
}

} // namespace h2::impl

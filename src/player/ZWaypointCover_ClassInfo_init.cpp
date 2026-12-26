// ZWaypointCover_ClassInfo_init -- 0x0050E680 -- startup function that fills in the static ZWaypointCover ClassInfo object (0x006AFD04).
//
//   uint32_t __cdecl ZWaypointCover_ClassInfo_init(void);          // no this, no arguments, plain RET; ECX/EDX at entry are not used (the original overwrites ECX)
//
// It only forwards to the ClassInfo constructor 0x0042CE60 (__thiscall, ECX = the ClassInfo object, 7 stack args, RET 28), in C argument order (the original pushes them reversed):
//   a1 = 0x0068E388 (name "ZWaypointCover")  a2 = 0x21 (object size)  a3 = 0x00684B2C (parent name "ZSTDOBJ")  a4 = 0x00200420  a5 = 0  a6 = 0  a7 = 0x00510360 (create function)
// EAX at the RET is the result of that constructor call (the original leaves it untouched), so it is returned here: the function is NOT void.
// Written as a __fastcall with two dummy register parameters so it fits the hook stub; the original reads neither.
// Nothing else is read or written. Verified in the function lab (tests/lab/ZWaypointCover_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWaypointCover_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006AFD04u),
                                  0x0068E388u, 0x21u, 0x00684B2Cu, 0x00200420u, 0u, 0u, 0x00510360u);
}

} // namespace h2::impl

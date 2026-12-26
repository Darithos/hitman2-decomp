// ZWINDOW_ClassInfo_init -- 0x004C3EF0 -- registers the runtime class info (ZWINDOW) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006ADFC4.
//
//   uint32_t __cdecl ZWINDOW_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006ADFC4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068AF08 ("ZWINDOW") a2=0x68 a3=0x0068AA9C ("ZWINGROUP") a4=0x00100031 a5=0 a6=0 a7=0x004C4280 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZWINDOW_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOW_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ADFC4),
                                  0x0068AF08u, 0x68u, 0x0068AA9Cu, 0x00100031u, 0u, 0u, 0x004C4280u);
}

} // namespace h2::impl

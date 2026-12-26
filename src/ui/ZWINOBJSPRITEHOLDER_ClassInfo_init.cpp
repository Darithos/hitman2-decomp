// ZWINOBJSPRITEHOLDER_ClassInfo_init -- 0x004B9BE0 -- registers the runtime class info (ZWINOBJSPRITEHOLDER) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006ADBA4.
//
//   uint32_t __cdecl ZWINOBJSPRITEHOLDER_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006ADBA4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068AABC ("ZWINOBJSPRITEHOLDER") a2=0x20 a3=0x00685398 ("ZLIST") a4=0x08000049 a5=0 a6=0 a7=0x004BBBF0 (ZWINOBJSPRITEHOLDER_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJSPRITEHOLDER_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ADBA4),
                                  0x0068AABCu, 0x20u, 0x00685398u, 0x08000049u, 0u, 0u, 0x004BBBF0u);
}

} // namespace h2::impl

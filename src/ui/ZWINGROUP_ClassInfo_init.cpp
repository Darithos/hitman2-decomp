// ZWINGROUP_ClassInfo_init -- 0x004B8F60 -- startup function that fills in the static ClassInfo object of ZWINGROUP by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZWINGROUP_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored (the original loads ECX itself)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last instruction before the RET, so the function is NOT void.
//
// callThis(0x0042CE60, 0x006ADC04, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068AA9C ("ZWINGROUP") a2=0x60 a3=0x00684BE4 ("ZGROUP") a4=0x0010002E a5=0 a6=0 a7=0x004BBB40 (ZWINGROUP_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZWINGROUP_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINGROUP_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006ADC04),
                                  0x0068AA9Cu, 0x60u, 0x00684BE4u, 0x0010002Eu, 0u, 0u, 0x004BBB40u);
}

} // namespace h2::impl

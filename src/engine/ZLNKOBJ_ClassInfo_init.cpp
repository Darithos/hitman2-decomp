// ZLNKOBJ_ClassInfo_init -- 0x0047B5A0 -- registers the runtime class info (ZLNKOBJ) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006ABC8C.
//
//   uint32_t __cdecl ZLNKOBJ_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original loads ECX itself)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006ABC8C, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00686404 ("ZLNKOBJ") a2=0x105 a3=0x00684B2C ("ZSTDOBJ") a4=0x00200006 a5=0 a6=0 a7=0x0047FE40 (ZLNKOBJ_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZLNKOBJ_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ABC8Cu),
                                  0x00686404u, 0x105u, 0x00684B2Cu, 0x00200006u, 0u, 0u, 0x0047FE40u);
}

} // namespace h2::impl

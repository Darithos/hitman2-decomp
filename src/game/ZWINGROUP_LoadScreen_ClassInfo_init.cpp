// ZWINGROUP_LoadScreen_ClassInfo_init -- 0x0054B690 -- registers the runtime class info (ZWINGROUP_LoadScreen) by calling the ClassInfo constructor 0x00447B50 on the static object 0x006B04D0.
//
//   uint32_t __cdecl ZWINGROUP_LoadScreen_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites them)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before POP/POP/RET.
//
// callThis(0x00447B50, 0x006B04D0, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x00692778 a2=0xF2 a3=0 a4=0x00692790 a5=0x0068AA9C a6=0 a7=0x17
//   a8..a11 = the 16-byte by-value block {0x00447B40, 0, 0, 0} (SUB ESP,0x10 then four stores, copied inline on the stack)
//   a12=0 a13=0x0054BAB0
// Nothing else is written or read; ESI/EDI are only saved and restored. Verified in the function lab (tests/lab/ZWINGROUP_LoadScreen_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINGROUP_LoadScreen_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006B04D0),
                                  0x00692778u, 0xF2u, 0u, 0x00692790u, 0x0068AA9Cu, 0u, 0x17u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0054BAB0u);
}

} // namespace h2::impl

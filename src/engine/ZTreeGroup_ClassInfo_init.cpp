// ZTreeGroup_ClassInfo_init -- 0x004553E0 -- registers the runtime class info (ZTreeGroup) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AB5A8.
//
//   uint32_t __cdecl ZTreeGroup_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006AB5A8, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00685B88 ("ZTreeGroup") a2=0x83 a3=0x00684BE4 a4=0x00100020 a5=0 a6=0 a7=0x004577A0 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZTreeGroup_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTreeGroup_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB5A8),
                                  0x00685B88u, 0x83u, 0x00684BE4u, 0x00100020u, 0u, 0u, 0x004577A0u);
}

} // namespace h2::impl

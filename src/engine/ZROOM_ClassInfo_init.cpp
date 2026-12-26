// ZROOM_ClassInfo_init -- 0x0044E2F0 -- registers the runtime class info (ZROOM) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AB4E4.
//
//   uint32_t __cdecl ZROOM_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006AB4E4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00684580 ("ZROOM") a2=0xB7 a3=0x00685B88 ("ZTreeGroup") a4=0x00100021 a5=0 a6=0 a7=0x0044F430 (ZROOM_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZROOM_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB4E4),
                                  0x00684580u, 0xB7u, 0x00685B88u, 0x00100021u, 0u, 0u, 0x0044F430u);
}

} // namespace h2::impl

// ZAllocMany_ClassInfo_init -- 0x0045FDC0 -- registers the runtime class info (ZAllocMany) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AB66C.
//
//   uint32_t __cdecl ZAllocMany_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// That callee writes EAX in full on its only path (mov eax,ecx = the ClassInfo object), so a plain callThis is exact.
//
// callThis(0x0042CE60, 0x006AB66C, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x006863B4 (class name)  a2=0x77  a3=0x00684BE4 (parent class name)  a4=0x001000CA  a5=0  a6=0  a7=0x00460710 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZAllocMany_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB66C),
                                  0x006863B4u, 0x77u, 0x00684BE4u, 0x001000CAu, 0u, 0u, 0x00460710u);
}

} // namespace h2::impl

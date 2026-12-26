// Z2DOBJ_ClassInfo_init -- 0x0042C7B0 -- registers the runtime class info (Z2DOBJ) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006A8C8C.
//
//   uint32_t __cdecl Z2DOBJ_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// That callee writes EAX in full on its only path (mov eax,ecx = the ClassInfo object), so a plain callThis is exact.
//
// callThis(0x0042CE60, 0x006A8C8C, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00684B24 (class name)  a2=0x19  a3=0x00684B2C (parent class name)  a4=0x0020000B  a5=0  a6=0  a7=0x0042CDB0 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/Z2DOBJ_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall Z2DOBJ_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006A8C8C),
                                  0x00684B24u, 0x19u, 0x00684B2Cu, 0x0020000Bu, 0u, 0u, 0x0042CDB0u);
}

} // namespace h2::impl

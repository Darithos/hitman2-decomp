// ZTemplate_ClassInfo_init -- 0x00442160 -- registers the runtime class info (ZTemplate) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AAFE8.
//
//   uint32_t __cdecl ZTemplate_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original loads ECX with the static object itself)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before its RET.
//
// callThis(0x0042CE60, 0x006AAFE8, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00685180 a2=0x5C a3=0x00684BE4 a4=0x001000E9 a5=0 a6=0 a7=0x004423F0
// Nothing else is written or read. Verified in the function lab (tests/lab/ZTemplate_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTemplate_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AAFE8),
                                  0x00685180u, 0x5Cu, 0x00684BE4u, 0x001000E9u, 0u, 0u, 0x004423F0u);
}

} // namespace h2::impl

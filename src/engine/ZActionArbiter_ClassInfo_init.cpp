// ZActionArbiter_ClassInfo_init -- 0x004611A0 -- registers the runtime class info (ZActionArbiter) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AB740.
//
//   uint32_t __cdecl ZActionArbiter_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// That callee writes EAX in full on its only path (mov eax,ecx = the ClassInfo object), so a plain callThis is exact.
//
// callThis(0x0042CE60, 0x006AB740, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068642C (class name)  a2=0x6B7  a3=0x00685398 (parent class name)  a4=0x080000C9  a5=0  a6=0  a7=0x00463440 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZActionArbiter_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActionArbiter_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB740),
                                  0x0068642Cu, 0x6B7u, 0x00685398u, 0x080000C9u, 0u, 0u, 0x00463440u);
}

} // namespace h2::impl

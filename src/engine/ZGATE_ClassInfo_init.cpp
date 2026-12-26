// ZGATE_ClassInfo_init -- 0x0043A580 -- registers the runtime class info (ZGATE) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AAEC4.
//
//   uint32_t __cdecl ZGATE_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// The callee starts with `mov eax, ecx` and never writes EAX again (it returns the ClassInfo object), so its EAX is fully written on every path: a plain call is enough
// (no entryEax / preload thunk).
//
// callThis(0x0042CE60, 0x006AAEC4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00684FA0 a2=0x59 a3=0x00684B2C a4=0x00200015 a5=0 a6=0 a7=0x0043B820 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZGATE_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGATE_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AAEC4),
                                  0x00684FA0u, 0x59u, 0x00684B2Cu, 0x00200015u, 0u, 0u, 0x0043B820u);
}

} // namespace h2::impl

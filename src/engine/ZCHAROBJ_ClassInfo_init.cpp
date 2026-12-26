// ZCHAROBJ_ClassInfo_init -- 0x004B8EA0 -- registers the runtime class info (ZCHAROBJ) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006ADC64.
//
//   uint32_t __cdecl ZCHAROBJ_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// 0x0042CE60 starts with `mov eax, ecx` and never writes EAX again, so that value is always `this` = 0x006ADC64 (checked in the asm).
//
// callThis(0x0042CE60, 0x006ADC64, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068AA88 ("ZCHAROBJ") a2=0x128 a3=0x0068AA94 ("ZWINOBJ") a4=0x0020002D a5=0 a6=0 a7=0x004BB9C0 (ZCHAROBJ_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZCHAROBJ_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCHAROBJ_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ADC64),
                                  0x0068AA88u, 0x128u, 0x0068AA94u, 0x0020002Du, 0u, 0u, 0x004BB9C0u);
}

} // namespace h2::impl

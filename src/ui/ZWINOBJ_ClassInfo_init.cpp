// ZWINOBJ_ClassInfo_init -- 0x004B8F00 -- registers the runtime class info (ZWINOBJ) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006ADC34.
//
//   uint32_t __cdecl ZWINOBJ_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX); no registers are saved
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006ADC34, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068AA94 a2=0x98 a3=0x00684B2C a4=0x0020002C a5=0 a6=0 a7=0x004BBA80
// Nothing else is written or read. Verified in the function lab (tests/lab/ZWINOBJ_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJ_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006ADC34),
                                  0x0068AA94u, 0x98u, 0x00684B2Cu, 0x0020002Cu, 0u, 0u, 0x004BBA80u);
}

} // namespace h2::impl

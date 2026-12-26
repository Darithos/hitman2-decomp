// ZHITMAN2_ClassInfo_init -- 0x005106E0 -- registers the runtime class info (ZHITMAN2) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AFD48.
//
//   uint32_t __cdecl ZHITMAN2_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006AFD48, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068EFCC a2=0x1263 a3=0x006860A4 a4=0x002003E8 a5=0 a6=0 a7=0x00521820 (the class's create routine)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZHITMAN2_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHITMAN2_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006AFD48),
                                  0x0068EFCCu, 0x00001263u, 0x006860A4u, 0x002003E8u, 0u, 0u, 0x00521820u);
}

} // namespace h2::impl

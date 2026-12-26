// CHM2Slider_ClassInfo_init -- 0x00533A90 -- registers the runtime class info (CHM2Slider) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AFF3C.
//
//   uint32_t __cdecl CHM2Slider_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// The real callee returns the ClassInfo object (its ECX, 0x006AFF3C) in EAX.
//
// callThis(0x0042CE60, 0x006AFF3C, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0069100C (class name) a2=0xFD (object size) a3=0x0068AEF8 (parent name) a4=0x0010042C (type id) a5=0 a6=0 a7=0x005349C0 (create routine)
// Nothing else is written or read. Verified in the function lab (tests/lab/CHM2Slider_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Slider_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AFF3C),
                                  0x0069100Cu, 0xFDu, 0x0068AEF8u, 0x0010042Cu, 0u, 0u, 0x005349C0u);
}

} // namespace h2::impl

// ZSlider_ClassInfo_init -- 0x004C2EA0 -- registers the runtime class info (ZSlider) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006ADF64.
//
//   uint32_t __cdecl ZSlider_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// The real callee writes `mov eax,ecx` as its second instruction and never changes EAX again (single RET 0x1C), i.e. it returns the ClassInfo object 0x006ADF64.
//
// callThis(0x0042CE60, 0x006ADF64, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068AEF8 (class name) a2=0xE9 (object size) a3=0x0068AE4C (parent name) a4=0x00100034 (type id) a5=0 a6=0 a7=0x004C39F0 (create routine)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZSlider_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ADF64),
                                  0x0068AEF8u, 0xE9u, 0x0068AE4Cu, 0x00100034u, 0u, 0u, 0x004C39F0u);
}

} // namespace h2::impl

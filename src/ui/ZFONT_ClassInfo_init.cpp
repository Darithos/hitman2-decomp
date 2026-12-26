// ZFONT_ClassInfo_init -- 0x004B8FC0 -- registers the runtime class info (ZFONT) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006ADBD4.
//
//   uint32_t __cdecl ZFONT_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX/EAX at entry are ignored (the original overwrites ECX and never reads the others)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// 0x0042CE60 always ends with `mov eax,ecx` (EAX = its `this`), so EAX is 0x006ADBD4 in the real game; the lab scripts a random value to prove the pass-through.
//
// callThis(0x0042CE60, 0x006ADBD4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068AAA8 ("ZFONT")  a2=0x98  a3=0x0068AA94 ("ZWINOBJ")  a4=0x0020002F  a5=0  a6=0  a7=0     (no create function: abstract class)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZFONT_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZFONT_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ADBD4),
                                  0x0068AAA8u, 0x98u, 0x0068AA94u, 0x0020002Fu, 0u, 0u, 0u);
}

} // namespace h2::impl

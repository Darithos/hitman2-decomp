// ZCloth_ClassInfo_init -- 0x00435C70 -- registers the runtime class info (ZCloth) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006A8DE0.
//
//   uint32_t __cdecl ZCloth_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// 0x0042CE60 starts with `mov eax, ecx` and never writes EAX again, so that value is always `this` = 0x006A8DE0 (checked in the asm).
//
// callThis(0x0042CE60, 0x006A8DE0, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00684EA0 ("ZCloth") a2=0xC8 a3=0x00684B2C ("ZSTDOBJ") a4=0x002000F6 a5=0 a6=0 a7=0x00438940 (ZCloth_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZCloth_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCloth_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006A8DE0),
                                  0x00684EA0u, 0xC8u, 0x00684B2Cu, 0x002000F6u, 0u, 0u, 0x00438940u);
}

} // namespace h2::impl

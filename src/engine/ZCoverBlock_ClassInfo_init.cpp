// ZCoverBlock_ClassInfo_init -- 0x0050E6E0 -- registers the runtime class info (ZCoverBlock) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AFCD4.
//
//   uint32_t __cdecl ZCoverBlock_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// Callee EAX (checked in the asm of 0x0042CE60): its single RET is preceded by `mov eax,ecx` at the very top and no other write to EAX, so it returns `this` (the static object) in
// full on every path, whatever EAX was at the call: a plain call that returns the result is exact (no entry-EAX preload needed).
//
// callThis(0x0042CE60, 0x006AFCD4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068E398 a2=0x3D a3=0x0068E388 a4=0x00200423 a5=0 a6=0 a7=0x00510410 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZCoverBlock_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCoverBlock_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AFCD4),
                                  0x0068E398u, 0x3Du, 0x0068E388u, 0x00200423u, 0u, 0u, 0x00510410u);
}

} // namespace h2::impl

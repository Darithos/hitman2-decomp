// ZEditorGroup_ClassInfo_init -- 0x0043EEA0 -- registers the runtime class info (ZEditorGroup) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AAF58.
//
//   uint32_t __cdecl ZEditorGroup_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// Callee EAX (checked in the asm of 0x0042CE60): its single RET is preceded by `mov eax,ecx` at the very top and no other write to EAX, so it returns `this` (the static object) in
// full on every path, whatever EAX was at the call: a plain call that returns the result is exact (no entry-EAX preload needed).
//
// callThis(0x0042CE60, 0x006AAF58, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00685150 a2=0x5C a3=0x00684BE4 a4=0x0010002B a5=0 a6=0 a7=0x004418B0 (the create function)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZEditorGroup_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEditorGroup_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AAF58),
                                  0x00685150u, 0x5Cu, 0x00684BE4u, 0x0010002Bu, 0u, 0u, 0x004418B0u);
}

} // namespace h2::impl

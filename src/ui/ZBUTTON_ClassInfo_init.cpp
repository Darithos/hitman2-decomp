// ZBUTTON_ClassInfo_init -- 0x004BE9B0 -- registers the runtime class info (ZBUTTON) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006ADD48.
//
//   uint32_t __cdecl ZBUTTON_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// 0x0042CE60 always ends with `mov eax,ecx` (EAX = its `this`), so EAX is 0x006ADD48 in the real game; the lab scripts a random value to prove the pass-through.
//
// callThis(0x0042CE60, 0x006ADD48, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068AC3C ("ZBUTTON")  a2=0xB4  a3=0x0068AE4C ("ZCONTROL")  a4=0x00100033  a5=0  a6=0  a7=0x004BEDF0 (the create function ZBUTTON_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZBUTTON_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBUTTON_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ADD48),
                                  0x0068AC3Cu, 0xB4u, 0x0068AE4Cu, 0x00100033u, 0u, 0u, 0x004BEDF0u);
}

} // namespace h2::impl

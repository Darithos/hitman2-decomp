// ZConditionList_ClassInfo_init -- 0x0046B1A0 -- registers the runtime class info (ZConditionList) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AB80C.
//
//   uint32_t __cdecl ZConditionList_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// 0x0042CE60 starts with `mov eax, ecx` and never writes EAX again, so that value is always `this` = 0x006AB80C (checked in the asm).
//
// callThis(0x0042CE60, 0x006AB80C, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00686970 ("ZConditionList") a2=0x66 a3=0x00685398 ("ZLIST") a4=0x080000C8 a5=0 a6=0 a7=0x0046F4E0 (ZConditionList_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZConditionList_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZConditionList_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB80C),
                                  0x00686970u, 0x66u, 0x00685398u, 0x080000C8u, 0u, 0u, 0x0046F4E0u);
}

} // namespace h2::impl

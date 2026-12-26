// ZCTRLIKLNKOBJ_ClassInfo_init -- 0x0046F6A0 -- registers the runtime class info (ZCTRLIKLNKOBJ) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AB8A4.
//
//   uint32_t __cdecl ZCTRLIKLNKOBJ_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// 0x0042CE60 starts with `mov eax, ecx` and never writes EAX again, so that value is always `this` = 0x006AB8A4 (checked in the asm).
//
// callThis(0x0042CE60, 0x006AB8A4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00686A30 ("ZCTRLIKLNKOBJ") a2=0x205 a3=0x00686A40 ("ZIKLNKOBJ") a4=0x00200074 a5=0 a6=0 a7=0x0046F870 (ZCTRLIKLNKOBJ_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZCTRLIKLNKOBJ_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCTRLIKLNKOBJ_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB8A4),
                                  0x00686A30u, 0x205u, 0x00686A40u, 0x00200074u, 0u, 0u, 0x0046F870u);
}

} // namespace h2::impl

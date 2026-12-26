// ZWINDOW_ExtrasMenu_ClassInfo_init -- 0x0054E130 -- registers the runtime class info (ZWINDOW_ExtrasMenu) by calling the ClassInfo constructor 0x00447B50 on the static object 0x006B0520.
//
//   uint32_t __cdecl ZWINDOW_ExtrasMenu_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites them)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before POP/POP/RET.
//
// callThis(0x00447B50, 0x006B0520, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x006929CC a2=0x9C a3=0 a4=0x006929E0 a5=0x0068AF08 a6=1 a7=0x37
//   a8..a11 = the 16-byte by-value block {0x00447B40, 0, 0, 0} (SUB ESP,0x10 then four stores, copied inline on the stack)
//   a12=0 a13=0x0054E2C0
// Nothing else is written or read; ESI/EDI are only saved and restored. Verified in the function lab (tests/lab/ZWINDOW_ExtrasMenu_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOW_ExtrasMenu_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006B0520),
                                  0x006929CCu, 0x9Cu, 0u, 0x006929E0u, 0x0068AF08u, 1u, 0x37u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0054E2C0u);
}

} // namespace h2::impl

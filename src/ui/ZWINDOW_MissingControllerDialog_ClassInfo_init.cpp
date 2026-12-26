// ZWINDOW_MissingControllerDialog_ClassInfo_init -- 0x005454C0 -- registers the runtime class info (ZWINDOW_MissingControllerDialog) by calling the ClassInfo constructor 0x00447B50 on the static object 0x006B0228.
//
//   uint32_t __cdecl ZWINDOW_MissingControllerDialog_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites them)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before POP/POP/RET.
//
// callThis(0x00447B50, 0x006B0228, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x00691EE0 a2=0xA7 a3=0 a4=0x00691EC8 a5=0x0068AF08 a6=0 a7=0x133
//   a8..a11 = the 16-byte by-value block {0x00447B40, 0, 0, 0} (SUB ESP,0x10 then four stores, copied inline on the stack)
//   a12=0 a13=0x00545590
// Nothing else is written or read; ESI/EDI are only saved and restored. Verified in the function lab (tests/lab/ZWINDOW_MissingControllerDialog_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOW_MissingControllerDialog_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006B0228),
                                  0x00691EE0u, 0xA7u, 0u, 0x00691EC8u, 0x0068AF08u, 0u, 0x133u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x00545590u);
}

} // namespace h2::impl

// ZLIST_SortCameraControls_ClassInfo_init -- 0x004C5850 -- registers the runtime class info by calling the ClassInfo constructor 0x00447B50 on the static object 0x006AE0F0.
//
//   uint32_t __cdecl ZLIST_SortCameraControls_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original loads ECX with the static object itself)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before its RET.
//
// callThis(0x00447B50, 0x006AE0F0, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068B0F4 a2=0x8C a3=0 a4=0x0068B110 a5=0x00685398 a6=0x2710 a7=0x37
//   a8=0x00447B40 a9=0 a10=0 a11=0      (a 16-byte struct {0x00447B40, 0, 0, 0} the original builds in place with `sub esp,0x10`; just 4 stack dwords for the callee)
//   a12=0 a13=0x004C72B0
// ESI/EDI are saved and restored by the original (push/pop); nothing else is written or read. Verified in the function lab (tests/lab/ZLIST_SortCameraControls_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIST_SortCameraControls_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AE0F0),
                                  0x0068B0F4u, 0x8Cu, 0u, 0x0068B110u, 0x00685398u, 0x2710u, 0x37u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004C72B0u);
}

} // namespace h2::impl

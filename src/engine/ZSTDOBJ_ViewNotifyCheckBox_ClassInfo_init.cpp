// ZSTDOBJ_ViewNotifyCheckBox_ClassInfo_init -- 0x004B0510 -- registers the runtime class info by calling the ClassInfo constructor 0x00447B50 on the static object 0x006AD640.
//
//   uint32_t __cdecl ZSTDOBJ_ViewNotifyCheckBox_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original loads ECX with the static object itself)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before its RET.
//
// callThis(0x00447B50, 0x006AD640, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x00689E54 a2=0x7A a3=0 a4=0x00689E70 a5=0x00684B2C a6=0x0 a7=0x217
//   a8=0x00447B40 a9=0 a10=0 a11=0      (a 16-byte struct {0x00447B40, 0, 0, 0} the original builds in place with `sub esp,0x10`; just 4 stack dwords for the callee)
//   a12=0 a13=0x004B0A90
// ESI/EDI are saved and restored by the original (push/pop); nothing else is written or read. Verified in the function lab (tests/lab/ZSTDOBJ_ViewNotifyCheckBox_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSTDOBJ_ViewNotifyCheckBox_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AD640),
                                  0x00689E54u, 0x7Au, 0u, 0x00689E70u, 0x00684B2Cu, 0x0u, 0x217u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004B0A90u);
}

} // namespace h2::impl

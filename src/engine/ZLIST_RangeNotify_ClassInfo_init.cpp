// ZLIST_RangeNotify_ClassInfo_init -- 0x0049FC40 -- registers the runtime class info (ZLIST_RangeNotify) by calling the ClassInfo constructor 0x00447B50 on the static object 0x006ACB50.
//
//   uint32_t __cdecl ZLIST_RangeNotify_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites them)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before POP/POP/RET.
//
// callThis(0x00447B50, 0x006ACB50, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x006895E4 a2=0xAE a3=0 a4=0x006895F8 a5=0x00685398 a6=0xA a7=0xD
//   a8..a11 = the 16-byte by-value block {0x00447B40, 0, 0, 0} (SUB ESP,0x10 then four stores, copied inline on the stack)
//   a12=0 a13=0x004A1070
// Nothing else is written or read; ESI/EDI are only saved and restored. Verified in the function lab (tests/lab/ZLIST_RangeNotify_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIST_RangeNotify_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006ACB50),
                                  0x006895E4u, 0xAEu, 0u, 0x006895F8u, 0x00685398u, 0xAu, 0xDu,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004A1070u);
}

} // namespace h2::impl

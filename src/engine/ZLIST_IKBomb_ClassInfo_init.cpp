// ZLIST_IKBomb_ClassInfo_init -- 0x0049D750 -- registers the runtime class info (ZLIST_IKBomb) by calling the ClassInfo constructor 0x00447B50 on the static object 0x006AC9F0.
//
//   uint32_t __cdecl ZLIST_IKBomb_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites them)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before POP/POP/RET.
//
// callThis(0x00447B50, 0x006AC9F0, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068935C a2=0x80 a3=0 a4=0x0068936C a5=0x00685398 a6=0 a7=0x2D
//   a8..a11 = the 16-byte by-value block {0x00447B40, 0, 0, 0} (SUB ESP,0x10 then four stores, copied inline on the stack)
//   a12=0 a13=0x0049D920
// Nothing else is written or read; ESI/EDI are only saved and restored. Verified in the function lab (tests/lab/ZLIST_IKBomb_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIST_IKBomb_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AC9F0),
                                  0x0068935Cu, 0x80u, 0u, 0x0068936Cu, 0x00685398u, 0u, 0x2Du,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0049D920u);
}

} // namespace h2::impl

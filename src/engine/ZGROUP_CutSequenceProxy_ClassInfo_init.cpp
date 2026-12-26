// ZGROUP_CutSequenceProxy_ClassInfo_init -- 0x00496E00 -- registers the runtime class info (ZGROUP_CutSequenceProxy) by calling the ClassInfo constructor 0x00447B50 on the static object 0x006AC208.
//
//   uint32_t __cdecl ZGROUP_CutSequenceProxy_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites them)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before POP/POP/RET.
//
// callThis(0x00447B50, 0x006AC208, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x00688C8C a2=0x7A a3=0 a4=0x00688CA4 a5=0x00684BE4 a6=1 a7=0x25
//   a8..a11 = the 16-byte by-value block {0x00447B40, 0, 0, 0} (SUB ESP,0x10 then four stores, copied inline on the stack)
//   a12=0 a13=0x004975E0
// Nothing else is written or read; ESI/EDI are only saved and restored. Verified in the function lab (tests/lab/ZGROUP_CutSequenceProxy_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGROUP_CutSequenceProxy_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AC208),
                                  0x00688C8Cu, 0x7Au, 0u, 0x00688CA4u, 0x00684BE4u, 1u, 0x25u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004975E0u);
}

} // namespace h2::impl

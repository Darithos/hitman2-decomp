// ZBulletMarks_ClassInfo_init -- 0x0044D440 -- registers the runtime class info (ZBulletMarks) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AB4B4.
//
//   uint32_t __cdecl ZBulletMarks_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
//
// callThis(0x0042CE60, 0x006AB4B4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00685AE4 ("ZBulletMarks") a2=0x958 a3=0x00684B2C ("ZSTDOBJ") a4=0x002000EE a5=0 a6=0 a7=0x0044E0A0 (ZBulletMarks_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZBulletMarks_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBulletMarks_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB4B4),
                                  0x00685AE4u, 0x958u, 0x00684B2Cu, 0x002000EEu, 0u, 0u, 0x0044E0A0u);
}

} // namespace h2::impl

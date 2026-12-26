// ZGROUP_SoundAnimation_ClassInfo_init -- 0x004A6F70 -- startup function that fills in the static ZGROUP_SoundAnimation ClassInfo object (0x006ACFB0).
//
//   uint32_t __cdecl ZGROUP_SoundAnimation_ClassInfo_init(void);   // no this, no arguments, plain RET; ECX/EDX at entry are not used
//
// It only forwards to the ClassInfo constructor 0x00447B50 (__thiscall, ECX = the ClassInfo object, 13 stack dwords, RET 52):
//   (name "ZGROUP_SoundAnimation" 0x00689A04, 0x99, 0, short name "SoundAnimation" 0x00689A1C, parent name "ZGROUP" 0x00684BE4, 0, 0x11,
//    then a 16-byte block passed BY VALUE = {0x00447B40, 0, 0, 0} (the original builds it on its stack with `sub esp,0x10` and four MOVs, EDI = its base),
//    then 0, create function 0x004AB950).
// The block is four ordinary stack dwords for the callee, so it is passed as four dword arguments here (the callee pops all 52 bytes either way).
// EAX at the RET is the result of that constructor call (the original leaves it untouched; ESI/EDI are restored), so it is returned here.
// Written as a __fastcall with two dummy register parameters so it fits the hook stub; the original reads neither.
// Verified in the function lab (tests/lab/ZGROUP_SoundAnimation_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGROUP_SoundAnimation_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006ACFB0u),
                                  0x00689A04u, 0x99u, 0u, 0x00689A1Cu, 0x00684BE4u, 0u, 0x11u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004AB950u);
}

} // namespace h2::impl

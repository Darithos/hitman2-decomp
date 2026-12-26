// ZGROUP_SigteCon_ClassInfo_init -- 0x004A2120 -- startup function that fills in the static ZGROUP_SigteCon ClassInfo object (0x006ACC90).
//
//   uint32_t __cdecl ZGROUP_SigteCon_ClassInfo_init(void);   // no this, no arguments, plain RET; ECX/EDX at entry are not used
//
// It only forwards to the ClassInfo constructor 0x00447B50 (__thiscall, ECX = the ClassInfo object, 13 stack dwords, RET 52):
//   (name "ZGROUP_SigteCon" 0x00689750, 0x100, 0, short name "SigteCon" 0x00689760, parent name "ZGROUP" 0x00684BE4, 0x4E20, 0x75,
//    then a 16-byte block passed BY VALUE = {0x00447B40, 0, 0, 0} (the original builds it on its stack with `sub esp,0x10` and four MOVs, EDI = its base),
//    then 0, create function 0x004A3130).
// The block is four ordinary stack dwords for the callee, so it is passed as four dword arguments here (the callee pops all 52 bytes either way).
// EAX at the RET is the result of that constructor call (the original leaves it untouched; ESI/EDI are restored), so it is returned here.
// Written as a __fastcall with two dummy register parameters so it fits the hook stub; the original reads neither.
// Verified in the function lab (tests/lab/ZGROUP_SigteCon_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGROUP_SigteCon_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006ACC90u),
                                  0x00689750u, 0x100u, 0u, 0x00689760u, 0x00684BE4u, 0x4E20u, 0x75u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004A3130u);
}

} // namespace h2::impl

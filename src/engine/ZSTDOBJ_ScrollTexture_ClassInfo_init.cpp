// ZSTDOBJ_ScrollTexture_ClassInfo_init -- 0x004AD2D0 -- startup function that fills in the static ZSTDOBJ_ScrollTexture ClassInfo object (0x006AD5A0).
//
//   uint32_t __cdecl ZSTDOBJ_ScrollTexture_ClassInfo_init(void);   // no this, no arguments, plain RET; ECX/EDX at entry are not used
//
// It only forwards to the ClassInfo constructor 0x00447B50 (__thiscall, ECX = the ClassInfo object, 13 stack dwords, RET 52):
//   (name "ZSTDOBJ_ScrollTexture" 0x00689C20, 0x9E, 0, short name "ScrollTexture" 0x00689C38, parent name "ZSTDOBJ" 0x00684B2C, 0, 0x15,
//    then a 16-byte block passed BY VALUE = {0x00447B40, 0, 0, 0} (the original builds it on its stack with `sub esp,0x10` and four MOVs, EDI = its base),
//    then 0, create function 0x004AEA10).
// The block is four ordinary stack dwords for the callee, so it is passed as four dword arguments here (the callee pops all 52 bytes either way).
// EAX at the RET is the result of that constructor call (the original leaves it untouched; ESI/EDI are restored), so it is returned here.
// Written as a __fastcall with two dummy register parameters so it fits the hook stub; the original reads neither.
// Verified in the function lab (tests/lab/ZSTDOBJ_ScrollTexture_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSTDOBJ_ScrollTexture_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AD5A0u),
                                  0x00689C20u, 0x9Eu, 0u, 0x00689C38u, 0x00684B2Cu, 0u, 0x15u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004AEA10u);
}

} // namespace h2::impl

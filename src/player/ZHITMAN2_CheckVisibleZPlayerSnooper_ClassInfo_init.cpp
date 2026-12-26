// ZHITMAN2_CheckVisibleZPlayerSnooper_ClassInfo_init -- 0x0052D9B0 -- startup function that fills in the static ClassInfo object of
// ZHITMAN2_CheckVisibleZPlayerSnooper by calling 0x00447B50.
//
//   uint32_t __cdecl ZHITMAN2_CheckVisibleZPlayerSnooper_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AFD90 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     0x0068F340, 0x84, 0, 0x00690810, 0x0068EFCC, 0, 0x35,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  0x0052DEB0 (the class's create routine)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// Verified in the function lab (tests/lab/ZHITMAN2_CheckVisibleZPlayerSnooper_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHITMAN2_CheckVisibleZPlayerSnooper_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AFD90),
                                  0x0068F340u, 0x00000084u, 0u, 0x00690810u, 0x0068EFCCu, 0u, 0x35u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0052DEB0u);
}

} // namespace h2::impl

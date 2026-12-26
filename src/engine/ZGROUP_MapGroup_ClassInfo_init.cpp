// ZGROUP_MapGroup_ClassInfo_init -- 0x0053ED90 -- startup function that fills in the static ClassInfo object of ZGROUP_MapGroup by calling 0x00447B50.
//
//   uint32_t __cdecl ZGROUP_MapGroup_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006B0120 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGROUP_MapGroup" (0x00691C2C), 0x72, 0, "MapGroup" (0x00691C3C), "ZGROUP" (0x00684BE4), 0, 7,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGROUP_MapGroup (0x00542890)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// Verified in the function lab (tests/lab/ZGROUP_MapGroup_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_MapGroup_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006B0120),
                                  0x00691C2Cu, 0x00000072u, 0u, 0x00691C3Cu, 0x00684BE4u, 0u, 7u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x00542890u);
}

} // namespace h2::impl

// ZLIST_ActionController_ClassInfo_init -- 0x00488910 -- startup function that fills in the static ClassInfo object of ZLIST_ActionController by calling 0x00447B50.
//
//   uint32_t __cdecl ZLIST_ActionController_ClassInfo_init(void);    // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006ABD90 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZLIST_ActionController" (0x00687F58), 0x6BA, 0, "ActionController" (0x00687F70), "ZLIST" (0x00685398), 0, 0x11,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  the routine at 0x0048AA40
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// Verified in the function lab (tests/lab/ZLIST_ActionController_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_ActionController_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006ABD90),
                                  0x00687F58u, 0x000006BAu, 0u, 0x00687F70u, 0x00685398u, 0u, 0x11u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0048AA40u);
}

} // namespace h2::impl

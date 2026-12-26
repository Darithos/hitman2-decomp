// ZGEOM_WeaponsAllowed_ClassInfo_init -- 0x004D6890 -- startup function that fills in the static ClassInfo object of ZGEOM_WeaponsAllowed by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_WeaponsAllowed_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AE850 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_WeaponsAllowed" (0x0068B970), 0x77, 0, "WeaponsAllowed" (0x0068B988), "ZGEOM" (0x00684D44), 0, 0x21,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGEOM_WeaponsAllowed (0x004D6BE0)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// Verified in the function lab (tests/lab/ZGEOM_WeaponsAllowed_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_WeaponsAllowed_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AE850),
                                  0x0068B970u, 0x00000077u, 0u, 0x0068B988u, 0x00684D44u, 0u, 0x21u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004D6BE0u);
}

} // namespace h2::impl

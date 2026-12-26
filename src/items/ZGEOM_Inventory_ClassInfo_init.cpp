// ZGEOM_Inventory_ClassInfo_init -- 0x0049DC10 -- startup function that fills in the static ClassInfo object of ZGEOM_Inventory by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_Inventory_ClassInfo_init(void);        // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006ACA60 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_Inventory" (0x00689374), 0x27A, 0, "Inventory" (0x00687960), "ZGEOM" (0x00684D44), 1, 0x67,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGEOM_Inventory (0x0049EF10)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// Verified in the function lab (tests/lab/ZGEOM_Inventory_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_Inventory_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006ACA60),
                                  0x00689374u, 0x0000027Au, 0u, 0x00687960u, 0x00684D44u, 1u, 0x67u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0049EF10u);
}

} // namespace h2::impl

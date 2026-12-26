// ZLIST_AddActorsFromGroupRecursive_ClassInfo_init -- 0x004D81B0 -- startup function that fills in the static ClassInfo object of ZLIST_AddActorsFromGroupRecursive by calling 0x00447B50.
//
//   uint32_t __cdecl ZLIST_AddActorsFromGroupRecursive_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AEA38 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZLIST_AddActorsFromGroupRecursive" (0x0068BB70), 0x76, 0, "AddActorsFromGroupRecursive" (0x0068BB94), "ZLIST" (0x00685398), 20000 (0x4E20), 7,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZLIST_AddActorsFromGroupRecursive (0x004D88F0)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// Verified in the function lab (tests/lab/ZLIST_AddActorsFromGroupRecursive_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_AddActorsFromGroupRecursive_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AEA38),
                                  0x0068BB70u, 0x00000076u, 0u, 0x0068BB94u, 0x00685398u, 0x00004E20u, 7u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004D88F0u);
}

} // namespace h2::impl

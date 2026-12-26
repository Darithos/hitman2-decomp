// ZGEOM_ItemState_ClassInfo_init -- 0x00472850 -- startup function that fills in the static ClassInfo object of ZGEOM_ItemState by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_ItemState_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006ABA60 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_ItemState" (0x006871D8), 0x119, 0, "ItemState" (0x006871E8), "ZGEOM" (0x00684D44), 0x0, 0x2A5,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGEOM_ItemState (0x0047A9E0)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void: the result of the call is returned.
// The callee 0x00447B50 begins with `mov eax, ecx` and has a single path to `ret 0x34` that never touches EAX again, so its EAX is always fully
// written (it returns the ClassInfo object); no entry-EAX preload is needed.
// Verified in the function lab (tests/lab/ZGEOM_ItemState_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_ItemState_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006ABA60),
                                  0x006871D8u, 0x00000119u, 0u, 0x006871E8u, 0x00684D44u, 0x00000000u, 0x000002A5u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0047A9E0u);
}

} // namespace h2::impl

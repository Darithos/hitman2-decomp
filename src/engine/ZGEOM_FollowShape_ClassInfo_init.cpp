// ZGEOM_FollowShape_ClassInfo_init -- 0x0049BC70 -- startup function that fills in the static ClassInfo object of ZGEOM_FollowShape by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_FollowShape_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AC668 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_FollowShape" (0x006892BC), 0x95, 0, "FollowShape" (0x006892D0), "ZGEOM" (0x00684D44), 0x0, 0x15,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGEOM_FollowShape (0x0049C490)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void: the result of the call is returned.
// The callee 0x00447B50 begins with `mov eax, ecx` and has a single path to `ret 0x34` that never touches EAX again, so its EAX is always fully
// written (it returns the ClassInfo object); no entry-EAX preload is needed.
// Verified in the function lab (tests/lab/ZGEOM_FollowShape_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_FollowShape_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AC668),
                                  0x006892BCu, 0x00000095u, 0u, 0x006892D0u, 0x00684D44u, 0x00000000u, 0x00000015u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0049C490u);
}

} // namespace h2::impl

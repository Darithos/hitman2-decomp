// ZGEOM_ActivateBinoculars_ClassInfo_init -- 0x004AE940 -- startup function that fills in the static ClassInfo object of ZGEOM_ActivateBinoculars by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_ActivateBinoculars_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AD370 (the static ClassInfo) and 13 stack dwords (RET 52). C argument order (the original pushes them in reverse):
//     0x00689D88, 0x74, 0, 0x00689DA4, 0x00684D44 ("ZGEOM"), 0x0, 0x25,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  0x004AEB60 (the create routine)
//
// The 16-byte record is fully written by the original before the call (all four dwords: EAX, ECX, EDX and ESI=0), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee 0x00447B50 starts with `mov eax, ecx` and never writes EAX again (it returns the ClassInfo object), so its EAX is always fully written on every path:
// a plain call is enough (no entryEax / preload thunk).
// Verified in the function lab (tests/lab/ZGEOM_ActivateBinoculars_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_ActivateBinoculars_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AD370),
                                  0x00689D88u, 0x00000074u, 0u, 0x00689DA4u, 0x00684D44u, 0x00000000u, 0x00000025u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004AEB60u);
}

} // namespace h2::impl

// ZGEOM_BlinkingLights_ClassInfo_init -- 0x004D5A70 -- startup function that fills in the static ClassInfo object of ZGEOM_BlinkingLights by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_BlinkingLights_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AE760 (the static ClassInfo) and 13 stack dwords (RET 52). C argument order (the original pushes them in reverse):
//     0x0068B8EC, 0x84, 0, 0x0068B904, 0x00684D44 ("ZGEOM"), 0x0, 0x27,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  0x004D6630 (the create routine)
//
// The 16-byte record is fully written by the original before the call (all four dwords: EAX, ECX, EDX and ESI=0), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee 0x00447B50 starts with `mov eax, ecx` and never writes EAX again (it returns the ClassInfo object), so its EAX is always fully written on every path:
// a plain call is enough (no entryEax / preload thunk).
// Verified in the function lab (tests/lab/ZGEOM_BlinkingLights_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_BlinkingLights_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AE760),
                                  0x0068B8ECu, 0x00000084u, 0u, 0x0068B904u, 0x00684D44u, 0x00000000u, 0x00000027u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004D6630u);
}

} // namespace h2::impl

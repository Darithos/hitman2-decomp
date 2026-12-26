// ZGEOM_DefaultAcusticEnv_ClassInfo_init -- 0x004A33F0 -- startup function that fills in the static ClassInfo object of ZGEOM_DefaultAcusticEnv by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_DefaultAcusticEnv_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AD2D0 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_DefaultAcusticEnv" (0x00689840), 0x72, 0, "DefaultAcusticEnv" (0x00689858), "ZGEOM" (0x00684D44), 0x0, 0x7,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  routine 0x004AB770
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee 0x00447B50 starts with `mov eax, ecx` and never writes EAX again (single path, ends in RET 0x34), so its EAX is always
// the full `this` (the ClassInfo object) and a plain callThis returns exactly what the original leaves in EAX.
// Verified in the function lab (tests/lab/ZGEOM_DefaultAcusticEnv_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_DefaultAcusticEnv_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AD2D0),
                                  0x00689840u, 0x0072u, 0u, 0x00689858u, 0x00684D44u, 0u, 7u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004AB770u);
}

} // namespace h2::impl

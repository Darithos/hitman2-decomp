// ZGEOM_CreateInstance_ClassInfo_init -- 0x0048F800 -- startup function that fills in the static ClassInfo object of ZGEOM_CreateInstance by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_CreateInstance_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AC070 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_CreateInstance" (0x006884F4), 0x82, 0, "CreateInstance" (0x0068850C), "ZGEOM" (0x00684D44), 0x0, 0x25,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  routine 0x0048FB10
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee 0x00447B50 starts with `mov eax, ecx` and never writes EAX again (single path, ends in RET 0x34), so its EAX is always
// the full `this` (the ClassInfo object) and a plain callThis returns exactly what the original leaves in EAX.
// Verified in the function lab (tests/lab/ZGEOM_CreateInstance_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_CreateInstance_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AC070),
                                  0x006884F4u, 0x0082u, 0u, 0x0068850Cu, 0x00684D44u, 0u, 0x0025u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0048FB10u);
}

} // namespace h2::impl

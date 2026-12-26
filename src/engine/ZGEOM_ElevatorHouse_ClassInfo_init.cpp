// ZGEOM_ElevatorHouse_ClassInfo_init -- 0x004D1DE0 -- startup function that fills in the static ClassInfo object of ZGEOM_ElevatorHouse by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_ElevatorHouse_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AE5D0 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_ElevatorHouse" (0x0068B618), 0x2B9, 0, "ElevatorHouse" (0x0068B62C), "ZGEOM" (0x00684D44), 0x5, 0x37,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  routine 0x004D3DA0
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee 0x00447B50 starts with `mov eax, ecx` and never writes EAX again (single path, ends in RET 0x34), so its EAX is always
// the full `this` (the ClassInfo object) and a plain callThis returns exactly what the original leaves in EAX.
// Verified in the function lab (tests/lab/ZGEOM_ElevatorHouse_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_ElevatorHouse_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AE5D0),
                                  0x0068B618u, 0x02B9u, 0u, 0x0068B62Cu, 0x00684D44u, 5u, 0x0037u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004D3DA0u);
}

} // namespace h2::impl

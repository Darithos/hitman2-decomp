// ZGEOM_RandomSoundController_ClassInfo_init -- 0x004A3650 -- startup function that fills in the static ClassInfo object of ZGEOM_RandomSoundController by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_RandomSoundController_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AD230 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_RandomSoundController" (0x00689880), 0x00000086, 0, "RandomSoundController" (0x0068989C), "ZGEOM" (0x00684D44), 0x00000000, 0x00000035,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGEOM_RandomSoundController (0x004AB7D0)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee ends in `mov eax, ecx` (it returns the ClassInfo object) on its only path, so its EAX is always fully written (no entry-EAX preload needed).
// Verified in the function lab (tests/lab/ZGEOM_RandomSoundController_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_RandomSoundController_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AD230),
                                  0x00689880u, 0x00000086u, 0u, 0x0068989Cu, 0x00684D44u, 0x00000000u, 0x00000035u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004AB7D0u);
}

} // namespace h2::impl

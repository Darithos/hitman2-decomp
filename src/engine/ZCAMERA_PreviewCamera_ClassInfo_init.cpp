// ZCAMERA_PreviewCamera_ClassInfo_init -- 0x00499DE0 -- startup function that fills in the static ClassInfo object of ZCAMERA_PreviewCamera by calling 0x00447B50.
//
//   uint32_t __cdecl ZCAMERA_PreviewCamera_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AC848 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZCAMERA_PreviewCamera" (0x006845AC), 0x89, 0, "PreviewCamera" (0x00689078), "ZCAMERA" (0x006845D0), 0, 0x111,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZCAMERA_PreviewCamera (0x0049C370)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee ends in `mov eax, ecx` (it returns the ClassInfo object), so its EAX is always fully written on its only path (checked in the asm).
// Verified in the function lab (tests/lab/ZCAMERA_PreviewCamera_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_PreviewCamera_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AC848),
                                  0x006845ACu, 0x00000089u, 0u, 0x00689078u, 0x006845D0u, 0u, 0x00000111u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0049C370u);
}

} // namespace h2::impl

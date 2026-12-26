// ZGEOM_MetalDetector_ClassInfo_init -- 0x004FF280 -- startup function that fills in the static ClassInfo object of ZGEOM_MetalDetector by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_MetalDetector_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AF5E8 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first (= C argument order):
//     "ZGEOM_MetalDetector" (0x0068D1B4), 0x7A, 0, "MetalDetector" (0x0068D1C8), "ZGEOM" (0x00684D44), 0x00, 0x27,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGEOM_MetalDetector (0x004FF820)
//
// The 16-byte record is fully written by the original before the call (all four dwords: EAX=0x447B40, then ECX=0, EDX=0, ESI=0), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void: it returns the callee's EAX.
// Callee-EAX rule checked in the asm of 0x00447B50: `mov eax,ecx` is its second instruction, EAX is never written again, it has a single RET 0x34 and no early exit, so
// it always returns its `this` (0x006AF5E8) in FULL EAX. A plain callThis therefore needs no EAX preload.
// Verified in the function lab (tests/lab/ZGEOM_MetalDetector_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_MetalDetector_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AF5E8),
                                  0x0068D1B4u, 0x0000007Au, 0u, 0x0068D1C8u, 0x00684D44u, 0x00000000u, 0x00000027u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004FF820u);
}

} // namespace h2::impl

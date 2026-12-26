// ZSTDOBJ_Guide_ClassInfo_init -- 0x004D89B0 -- startup function that fills in the static ClassInfo object of ZSTDOBJ_Guide by calling 0x00447B50.
//
//   uint32_t __cdecl ZSTDOBJ_Guide_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AEAD8 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZSTDOBJ_Guide" (0x0068BBB0), 0x7E, 0, "Guide" (0x0068BBC0), "ZSTDOBJ" (0x00684B2C), 0, 0x15,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZSTDOBJ_Guide (0x004D8DB0)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// Verified in the function lab (tests/lab/ZSTDOBJ_Guide_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSTDOBJ_Guide_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AEAD8),
                                  0x0068BBB0u, 0x0000007Eu, 0u, 0x0068BBC0u, 0x00684B2Cu, 0u, 0x15u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004D8DB0u);
}

} // namespace h2::impl

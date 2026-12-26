// ZGEOM_MsgForwardToActors_ClassInfo_init -- 0x004885F0 -- startup function that fills in the static ClassInfo object of ZGEOM_MsgForwardToActors by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_MsgForwardToActors_ClassInfo_init(void);    // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006ABDE0 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first (= C argument order):
//     "ZGEOM_MsgForwardToActors" (0x00687F28), 0x7E, 0, "MsgForwardToActors" (0x00687F44), "ZGEOM" (0x00684D44), 0, 0x25,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGEOM_MsgForwardToActors (0x0048AA10)
//
// The 16-byte record is fully written by the original before the call (all four dwords: EAX=0x447B40, then ECX=0, EDX=0, ESI=0), so it is reproduced as four explicit dwords.
// 0x00447B50 always ends with EAX = its `this`, so EAX is 0x006ABDE0 in the real game; the lab scripts a random value to prove the pass-through.
// Verified in the function lab (tests/lab/ZGEOM_MsgForwardToActors_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_MsgForwardToActors_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006ABDE0),
                                  0x00687F28u, 0x0000007Eu, 0u, 0x00687F44u, 0x00684D44u, 0u, 0x25u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0048AA10u);
}

} // namespace h2::impl

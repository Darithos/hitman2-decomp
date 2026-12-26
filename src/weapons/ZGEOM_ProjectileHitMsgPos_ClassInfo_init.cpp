// ZGEOM_ProjectileHitMsgPos_ClassInfo_init -- 0x004D75A0 -- registers the ClassInfo of "ZGEOM_ProjectileHitMsgPos" by calling the ClassInfo constructor 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_ProjectileHitMsgPos_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x00447B50 call (last call before the RET, nothing overwrites it)
//
// callThis(0x00447B50, ECX = 0x006AE948 (the static ClassInfo object), 13 stack args):
//   name "ZGEOM_ProjectileHitMsgPos" (0x0068BA9C), 0x85, 0, "ProjectileHitMsgPos" (0x0068BAB8), "ZGEOM" (0x00684D44), 0, 0x21,
//   a 16-byte record passed BY VALUE as four dwords { 0x00447B40, 0, 0, 0 }, 0, create routine 0x004D7940.
// The original builds the record in a 16-byte stack area (`sub esp,0x10`) and pushes the first dword it needs last; the callee RET 52 pops all 13 dwords.
// The function takes no arguments: ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZGEOM_ProjectileHitMsgPos_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_ProjectileHitMsgPos_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AE948u),
                                  0x0068BA9Cu,    // class name string "ZGEOM_ProjectileHitMsgPos"
                                  0x85u,
                                  0u,
                                  0x0068BAB8u,    // "ProjectileHitMsgPos"
                                  0x00684D44u,    // "ZGEOM"
                                  0u,
                                  0x21u,
                                  0x00447B40u,    // the by-value record: { 0x00447B40, 0, 0, 0 }
                                  0u,
                                  0u,
                                  0u,
                                  0u,
                                  0x004D7940u);   // create routine
}

} // namespace h2::impl

// ZHM2OverlayCamera_ClassInfo_init -- 0x004EF230 -- registers a static ClassInfo object by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZHM2OverlayCamera_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (the last instruction before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AEEF4 (the static ClassInfo object), 7 stack args):
//   name 0x0068C168, size 0x19A, parent name 0x006845D0, type id 0x00400426, 0, 0, create routine 0x004EF5D0.
// The callee (RET 28) pops the 7 dwords and returns its ECX (the ClassInfo object) in EAX on its only path (`mov eax,ecx` is its second instruction, EAX is never changed afterwards,
// single RET 0x1c; read in decomp/lab/0042CE60.asm), so no entry-EAX preload is needed; we return that result as the original does.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZHM2OverlayCamera_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2OverlayCamera_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AEEF4u),
                                  0x0068C168u,    // name
                                  0x19Au,          // object size
                                  0x006845D0u,    // parent name
                                  0x00400426u,    // type id
                                  0u,
                                  0u,
                                  0x004EF5D0u);   // create routine
}

} // namespace h2::impl

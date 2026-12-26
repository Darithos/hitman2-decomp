// ZParticleController_ClassInfo_init -- 0x00445BA0 -- registers the ClassInfo of "ZParticleController" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZParticleController_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AB2D4 (the static ClassInfo object), 7 stack args):
//   name 0x00685568 ("ZParticleController"), size 0x28426 (as pushed by the original), parent name 0x00684B2C ("ZSTDOBJ"), type id 0x002000E4, 0, 0, create routine 0x00447A10.
// The callee (RET 28) pops the 7 dwords and always returns its ECX (the ClassInfo object) in EAX (`mov eax,ecx` is its second instruction, no path writes EAX again),
// so there is no partial-EAX exposure; we return that result as the original does.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZParticleController_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleController_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB2D4u),
                                  0x00685568u,    // name
                                  0x28426u,       // object size field (as pushed)
                                  0x00684B2Cu,    // parent name
                                  0x002000E4u,    // type id
                                  0u,
                                  0u,
                                  0x00447A10u);   // create routine
}

} // namespace h2::impl

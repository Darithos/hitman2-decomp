// ZPathfinder3_ClassInfo_init -- 0x0059A610 -- registers the ClassInfo of "ZPathfinder3" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZPathfinder3_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (the last instruction before the RET)
//
// callThis(0x0042CE60, ECX = 0x006B6680 (the static ClassInfo object), 7 stack args):
//   name 0x0069668C, size 0x98, parent name 0x00684B2C, type id 0x00200075, 0, 0, create routine 0x0059AFA0.
// The callee (RET 28) pops the 7 dwords and returns its ECX (the ClassInfo object) in EAX on its only path (`mov eax,ecx` as its second instruction, never changed afterwards);
// we return that result as the original does (the full 32 bits, so a uint32_t, not a void).
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZPathfinder3_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006B6680u),
                                  0x0069668Cu,    // name
                                  0x98u,          // object size
                                  0x00684B2Cu,    // parent name
                                  0x00200075u,    // type id
                                  0u,
                                  0u,
                                  0x0059AFA0u);   // create routine
}

} // namespace h2::impl

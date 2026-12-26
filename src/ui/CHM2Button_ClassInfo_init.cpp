// CHM2Button_ClassInfo_init -- 0x00533A30 -- registers the ClassInfo of "CHM2Button" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl CHM2Button_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AFF6C (the static ClassInfo object), 7 stack args):
//   name 0x00691000, size 0xC4, parent name 0x0068AC3C ("ZBUTTON"), type id 0x0010042B, 0, 0, create routine 0x00534900.
// The callee RET 28 pops the 7 dwords and returns the ClassInfo object (its ECX) in EAX; we return that result as the original does.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/CHM2Button_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Button_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AFF6Cu),
                                  0x00691000u,    // name
                                  0xC4u,          // object size
                                  0x0068AC3Cu,    // parent name
                                  0x0010042Bu,    // type id
                                  0u,
                                  0u,
                                  0x00534900u);   // create routine
}

} // namespace h2::impl

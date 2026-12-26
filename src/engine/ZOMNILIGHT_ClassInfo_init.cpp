// ZOMNILIGHT_ClassInfo_init -- 0x00442680 -- registers the ClassInfo of "ZOMNILIGHT" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZOMNILIGHT_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AB168 (the static ClassInfo object), 7 stack args):
//   name 0x00685300 ("ZOMNILIGHT"), size 0x1C, parent name 0x00684F84 ("ZLIGHT"), type id 0x00800024, 0, 0, create routine 0x004447C0.
// The callee RET 28 pops the 7 dwords and returns the ClassInfo object (its ECX, `mov eax,ecx` is its first write to EAX and it never changes it) in EAX; we return
// that result as the original does.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZOMNILIGHT_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZOMNILIGHT_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB168u),
                                  0x00685300u,    // name
                                  0x1Cu,          // object size
                                  0x00684F84u,    // parent name
                                  0x00800024u,    // type id
                                  0u,
                                  0u,
                                  0x004447C0u);   // create routine
}

} // namespace h2::impl

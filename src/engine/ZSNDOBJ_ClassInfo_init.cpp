// ZSNDOBJ_ClassInfo_init -- 0x00454540 -- registers the ClassInfo of "ZSNDOBJ" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZSNDOBJ_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (the last instruction before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AB548 (the static ClassInfo object), 7 stack args):
//   name 0x00685CC8, size 0x21, parent name 0x00684B2C, type id 0x00200012, 0, 0, create routine 0x00454FF0.
// The callee (RET 28) pops the 7 dwords and returns its ECX (the ClassInfo object) in EAX on its only path (`mov eax,ecx` as its second instruction, never changed afterwards);
// we return that result as the original does (the full 32 bits, so a uint32_t, not a void).
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZSNDOBJ_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSNDOBJ_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB548u),
                                  0x00685CC8u,    // name
                                  0x21u,          // object size
                                  0x00684B2Cu,    // parent name
                                  0x00200012u,    // type id
                                  0u,
                                  0u,
                                  0x00454FF0u);   // create routine
}

} // namespace h2::impl

// ZBOUND_ClassInfo_init -- 0x0042F440 -- registers the ClassInfo of "ZBOUND" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZBOUND_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (the last instruction before the RET)
//
// callThis(0x0042CE60, ECX = 0x006A8D4C (the static ClassInfo object), 7 stack args):
//   name 0x00684BCC, size 0x18, parent name 0x00684B2C, type id 0x0020001C, 0, 0, create routine 0x0042F520.
// The callee (RET 28) pops the 7 dwords and returns its ECX (the ClassInfo object) in EAX on its only path (`mov eax,ecx` first, never changed); we return that result as the original does.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZBOUND_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBOUND_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006A8D4Cu),
                                  0x00684BCCu,    // name
                                  0x18u,          // object size
                                  0x00684B2Cu,    // parent name
                                  0x0020001Cu,    // type id
                                  0u,
                                  0u,
                                  0x0042F520u);   // create routine
}

} // namespace h2::impl

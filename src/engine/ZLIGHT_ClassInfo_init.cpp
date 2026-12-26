// ZLIGHT_ClassInfo_init -- 0x00442560 -- registers the ClassInfo of "ZLIGHT" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZLIGHT_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (the last instruction before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AB1F8 (the static ClassInfo object), 7 stack args):
//   name 0x00684F84, size 0x1C, parent name 0x00684D44, type id 0x80800004, 0, 0, create routine 0 (the original pushes seven dwords: 0,0,0,0x80800004,0x684D44,0x1C,0x684F84).
// The callee (RET 28) pops the 7 dwords and returns its ECX (the ClassInfo object) in EAX on its only path (`mov eax,ecx` as its second instruction, never changed; read in
// decomp\lab\0042CE60.asm); we return that result as the original does. ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZLIGHT_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIGHT_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB1F8u),
                                  0x00684F84u,    // name
                                  0x1Cu,          // object size
                                  0x00684D44u,    // parent name
                                  0x80800004u,    // type id
                                  0u,
                                  0u,
                                  0u);            // create routine (none)
}

} // namespace h2::impl

// ZLNKWHANDS_ClassInfo_init -- 0x0047FF10 -- registers the ClassInfo of "ZLNKWHANDS" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZLNKWHANDS_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (the last instruction before the RET)
//
// callThis(0x0042CE60, ECX = 0x006ABCBC (the static ClassInfo object), 7 stack args):
//   name 0x006860AC, size 0x43B, parent name 0x00686A30, type id 0x00200073, 0, 0, create routine 0x00484A50.
// The callee (RET 28) pops the 7 dwords and returns its ECX (the ClassInfo object) in EAX on its only path (`mov eax,ecx` as its second instruction, never changed; read in
// decomp\lab\0042CE60.asm); we return that result as the original does. ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZLNKWHANDS_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ABCBCu),
                                  0x006860ACu,    // name
                                  0x43Bu,         // object size
                                  0x00686A30u,    // parent name
                                  0x00200073u,    // type id
                                  0u,
                                  0u,
                                  0x00484A50u);   // create routine
}

} // namespace h2::impl

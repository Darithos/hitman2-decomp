// ZBloodSplatters_ClassInfo_init -- 0x0044D6A0 -- registers the ClassInfo of "ZBloodSplatters" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZBloodSplatters_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (the last instruction before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AB484 (the static ClassInfo object), 7 stack args):
//   name 0x00685B04, size 0x638C, parent name 0x00684B2C, type id 0x002000F1, 0, 0, create routine 0x0044E160.
// The callee (RET 28) pops the 7 dwords and returns its ECX (the ClassInfo object) in EAX on its only path (`mov eax,ecx` first, never changed); we return that result as the original does.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZBloodSplatters_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBloodSplatters_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB484u),
                                  0x00685B04u,    // name
                                  0x638Cu,          // object size
                                  0x00684B2Cu,    // parent name
                                  0x002000F1u,    // type id
                                  0u,
                                  0u,
                                  0x0044E160u);   // create routine
}

} // namespace h2::impl

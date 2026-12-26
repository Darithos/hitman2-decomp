// ZGateLightSquareSpotMaster_ClassInfo_init -- 0x00442800 -- registers a static ClassInfo object by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZGateLightSquareSpotMaster_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (the last instruction before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AB0A8 (the static ClassInfo object), 7 stack args):
//   name 0x00685344, size 0x20, parent name 0x006852EC, type id 0x008000F7, 0, 0, create routine 0x00444A80.
// The callee (RET 28) pops the 7 dwords and returns its ECX (the ClassInfo object) in EAX on its only path (`mov eax,ecx` is its second instruction, EAX is never changed afterwards,
// single RET 0x1c; read in decomp/lab/0042CE60.asm), so no entry-EAX preload is needed; we return that result as the original does.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZGateLightSquareSpotMaster_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGateLightSquareSpotMaster_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB0A8u),
                                  0x00685344u,    // name
                                  0x20u,          // object size
                                  0x006852ECu,    // parent name
                                  0x008000F7u,    // type id
                                  0u,
                                  0u,
                                  0x00444A80u);   // create routine
}

} // namespace h2::impl

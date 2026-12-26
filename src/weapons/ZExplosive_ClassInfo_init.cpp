// ZExplosive_ClassInfo_init -- 0x00503D50 -- registers the ClassInfo of "ZExplosive" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZExplosive_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AFA7C (the static ClassInfo object), 7 stack args):
//   name "ZExplosive" (0x0068D938), 0x58, parent name "ZSTDOBJ" (0x00684B2C), 0x20041E, 0, 0, create routine 0x005059A0.
// The callee RET 28 pops the 7 dwords. ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZExplosive_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZExplosive_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AFA7Cu),
                                  0x0068D938u,    // "ZExplosive"
                                  0x58u,
                                  0x00684B2Cu,    // "ZSTDOBJ"
                                  0x0020041Eu,
                                  0u,
                                  0u,
                                  0x005059A0u);   // create routine
}

} // namespace h2::impl

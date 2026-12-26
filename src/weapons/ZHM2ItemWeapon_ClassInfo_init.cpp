// ZHM2ItemWeapon_ClassInfo_init -- 0x00503CF0 -- registers the ClassInfo of "ZHM2ItemWeapon" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZHM2ItemWeapon_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AFAAC (the static ClassInfo object), 7 stack args):
//   name "ZHM2ItemWeapon" (0x0068D928), 0x105, parent name "ZItemWeapon" (0x006871A4), 0x10042A, 0, 0, create routine 0x005058E0.
// The callee RET 28 pops the 7 dwords. ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZHM2ItemWeapon_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2ItemWeapon_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AFAACu),
                                  0x0068D928u,    // "ZHM2ItemWeapon"
                                  0x105u,
                                  0x006871A4u,    // "ZItemWeapon"
                                  0x0010042Au,
                                  0u,
                                  0u,
                                  0x005058E0u);   // create routine
}

} // namespace h2::impl

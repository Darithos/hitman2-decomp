// ZHM2ItemTemplateWeapon_ClassInfo_init -- 0x00503C90 -- registers the ClassInfo of "ZHM2ItemTemplateWeapon" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZHM2ItemTemplateWeapon_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AFADC (the static ClassInfo object), 7 stack args):
//   name "ZHM2ItemTemplateWeapon" (0x0068D910), 0x12B, parent name "ZItemTemplateWeapon" (0x0068715C), 0x100429, 0, 0, create routine 0x00505820.
// The callee RET 28 pops the 7 dwords. ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZHM2ItemTemplateWeapon_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2ItemTemplateWeapon_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AFADCu),
                                  0x0068D910u,    // "ZHM2ItemTemplateWeapon"
                                  0x12Bu,
                                  0x0068715Cu,    // "ZItemTemplateWeapon"
                                  0x00100429u,
                                  0u,
                                  0u,
                                  0x00505820u);   // create routine
}

} // namespace h2::impl

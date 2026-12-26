// ZLightOverlay_ClassInfo_init -- 0x0047ACF0 -- registers the ClassInfo of ZLightOverlay by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZLightOverlay_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006ABC5C (the static ClassInfo object), 7 stack args):
//   name 0x006877C4, size 0x8C, parent name 0x00684B2C, type id 0x002000FC, 0x4E20, 0, create routine 0x0047B4D0.
// The callee (RET 28) ends with `mov eax,ecx ... ret 0x1C` on its only path, so it writes ALL of EAX (the ClassInfo object); no entry-EAX dependence.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZLightOverlay_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLightOverlay_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ABC5Cu),
                                  0x006877C4u,    // name
                                  0x8Cu,          // object size
                                  0x00684B2Cu,    // parent name
                                  0x002000FCu,    // type id
                                  0x4E20u,
                                  0u,
                                  0x0047B4D0u);   // create routine
}

} // namespace h2::impl

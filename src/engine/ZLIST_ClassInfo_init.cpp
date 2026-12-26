// ZLIST_ClassInfo_init -- 0x00444D50 -- registers the ClassInfo of "ZLIST" by calling the ClassInfo constructor 0x0042CE60 on the static ClassInfo object 0x006AB228.
//
//   uint32_t __cdecl ZLIST_ClassInfo_init(void);     // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET, nothing overwrites it)
//
// callThis(0x0042CE60, ECX = 0x006AB228 (the static ClassInfo object), 7 stack args; the callee pops them with RET 28):
//   name "ZLIST" (0x00685398), 0x20, parent name "ZGEOM" (0x00684D44), 0x0800001A, 0, 0, create routine 0x00445650.
// (pushed in the reverse order: 0x00445650 first, 0x00685398 last).
// The function takes no arguments: ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZLIST_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB228u),
                                  0x00685398u,    // class name string "ZLIST"
                                  0x20u,
                                  0x00684D44u,    // parent class name string "ZGEOM"
                                  0x0800001Au,
                                  0u,
                                  0u,
                                  0x00445650u);   // create routine
}

} // namespace h2::impl

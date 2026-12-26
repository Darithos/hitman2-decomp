// ZIKLNKOBJ_ClassInfo_init -- 0x0046F940 -- registers the ClassInfo of "ZIKLNKOBJ" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZIKLNKOBJ_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006AB8D4 (the static ClassInfo object), 7 stack args):
//   name 0x00686A40, size 0x1F9, parent name 0x00686404, type id 0x00200027, 0, 0, create routine 0x00472170.
// The callee (0x0042CE60) starts with `mov edx,[esp+8] ; mov eax,ecx`, never touches EAX again and ends in a single `ret 0x1c`: it returns the ClassInfo object (its ECX) in the FULL
// EAX on its only path, so the plain call result is exactly the original's EAX (no entry-EAX dependence, no thunk needed).
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AB8D4u),
                                  0x00686A40u,    // name
                                  0x1F9u,         // object size
                                  0x00686404u,    // parent name
                                  0x00200027u,    // type id
                                  0u,
                                  0u,
                                  0x00472170u);   // create routine
}

} // namespace h2::impl

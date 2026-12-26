// ZWinGfxHandler_ClassInfo_init -- 0x004BBF40 -- registers the ClassInfo of "ZWinGfxHandler" by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZWinGfxHandler_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006ADC94 (the static ClassInfo object), 7 stack args):
//   name 0x0068ABFC, size 0xA0, parent name 0x0068AA9C, type id 0x00100047, 0, 0, create routine 0x004BC740.
// The callee (0x0042CE60) starts with `mov eax,ecx`, never touches EAX again and ends in a single `ret 0x1c`: it returns the ClassInfo object (its ECX) in the FULL EAX on
// its only path, so the plain call result is exactly the original's EAX (no entry-EAX dependence, no thunk needed).
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZWinGfxHandler_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWinGfxHandler_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006ADC94u),
                                  0x0068ABFCu,    // name
                                  0xA0u,          // object size
                                  0x0068AA9Cu,    // parent name
                                  0x00100047u,    // type id
                                  0u,
                                  0u,
                                  0x004BC740u);   // create routine
}

} // namespace h2::impl

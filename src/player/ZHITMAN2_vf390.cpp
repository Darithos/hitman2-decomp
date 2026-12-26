// ZHITMAN2 vtable slot 390 -- 0x0051F680 -- call this.vf340(), then call 0x0047B880 on the argument object with (1000.0f, 0x005218E0, 0).
//
//   uint32_t __thiscall ZHITMAN2_vf390(ZHITMAN2* this, void* obj);   // RET 4; EAX = the result of the 0x0047B880 call (the last instruction before RET)
//
// this.vf340();                                                      // vtable slot 340 (disp 0x550), no arguments, result discarded
// return callThis(0x0047B880, obj, 0x447A0000 /* 1000.0f bits */, 0x005218E0, 0);     // __thiscall, RET 12 = 3 stack dwords; the original pushes 0, 0x5218E0, 0x447A0000
// `obj` is read from the stack argument after the vf340 call (never from memory). Verified in the function lab (tests/lab/ZHITMAN2_vf390.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHITMAN2_vf390(void* self, void* /*edx*/, void* obj) {
    h2::vcall<uint32_t>(self, 340);
    return h2::callThis<uint32_t>(0x0047B880, obj, 0x447A0000u, 0x005218E0u, 0u);
}

} // namespace h2::impl

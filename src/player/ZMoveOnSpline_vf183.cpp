// ZMoveOnSpline vtable slot 183 -- 0x00592CE0 -- convert a reference with the helper object at g_pSysInterface+0x98 and pass it to vf184 together with the first argument.
//
//   uint32_t __thiscall ZMoveOnSpline_vf183(ZMoveOnSpline* this, uint32_t a1, uint32_t a2);       // RET 8; EAX = the result of vf184
//
// helper = [0x006A8C64]->0x98;                                   // g_pSysInterface (global POINTER, used unchecked)
// r = 0x00424330(helper /*ECX*/, a2);                            // GeomRefToPtr, __thiscall, 1 stack arg; the result is only an argument below
// return this.vf184(a1, r);                                      // vtable +0x2E0, 2 stack args (a1 pushed LAST = first argument)
// Callee-EAX: EAX is the virtual call's result (receiver = this: ZMoveOnSpline and its descendants; the audit finds no slot-184 target that leaves EAX untouched, so a plain call is exact; the
// original's EAX at the call is a1). 0x00424330's result is consumed as a full register.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZMoveOnSpline_vf183.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMoveOnSpline_vf183(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, helper, a2);
    return h2::vcall<uint32_t>(self, 184, a1, r);
}

} // namespace h2::impl

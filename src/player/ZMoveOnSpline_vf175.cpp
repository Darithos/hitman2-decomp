// ZMoveOnSpline vtable slot 175 -- 0x00592A40 -- ask the object at this+0x5C (vtable slot 7) for a pointer and convert it to a reference with the helper object kept at g_pSysInterface+0x98.
//
//   uint32_t __thiscall ZMoveOnSpline_vf175(ZMoveOnSpline* this);            // plain RET; EAX = the result of 0x00424310 (GeomPtrToRef)
//
// p = this->0x5C;                                                // an object of an unknown class
// v = p.vf7();                                                   // vtable +0x1C, no stack args; the result is passed on as a full register
// helper = [0x006A8C64]->0x98;                                   // g_pSysInterface (global POINTER, used unchecked)
// return 0x00424310(helper /*ECX*/, v);                          // __thiscall, 1 stack arg (RET)
// Callee-EAX: 0x00424310 is `mov ecx,[ecx+4]; jmp 0x004283E0`; 0x004283E0 writes the whole of EAX on every path (audit: not leaky), so a plain call keeps the result. The slot-7 result is only an
// argument (never left in EAX), so which classes' slot 7 leaves EAX untouched does not matter.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZMoveOnSpline_vf175.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMoveOnSpline_vf175(void* self, void* /*edx*/) {
    void* const p = h2::rdp(self, 0x5C);
    const uint32_t v = h2::vcall<uint32_t>(p, 7);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424310, helper, v);
}

} // namespace h2::impl

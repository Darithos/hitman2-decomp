// FUN_00588940 -- 0x00588940 -- serialise a List script call: forward (a1, a2) to the base method 0x0058A350, then write this[+0x14] as a geometry REFERENCE into the stream object
// stored at a1+0x15. Vtable slot 3 of the stored vtable 0x0065DB08 (data reference 0x0065DB14), also slots of three other vtables (0x0065D57C, 0x0065D5C4, 0x0065DC24) and the call at
// 0x00584A7E (FUN_00584A70).
//
//   void* __thiscall FUN_00588940(ZListIf* this, ZCallStream* a1, uint32_t a2);     // RET 8; EAX = the stream (= [a1+0x15]) returned by operator<<
//
//   FUN_0058A350(this, a1, a2);                         // call 0x0058A350, thiscall, RET 8; result ignored (EAX is rewritten below)
//   p   = [this + 0x14];                                // read AFTER the call
//   sys = [0x006A8C64];                                 // g_pSysInterface, read once after the call
//   s   = [a1 + 0x15];                                  // a dword at an ODD offset (packed record), read after the call
//   ref = GeomPtrToRef(sys->engine /*[sys+0x98]*/, p);  // call 0x00424310, thiscall, RET 4; ECX = [sys+0x98]
//   return operator<<(s, ref);                          // call 0x0042BDC0, thiscall with ECX = s, RET 4; it ends in `mov eax,esi` so EAX = s on every path (full EAX)
//
// Callee-EAX: the last call (0x0042BDC0) writes all of EAX on its only path, so its result is returned plainly. 0x00424310 -> 0x004283E0 writes EAX on every path.
// Global read: 0x006A8C64. Verified in the function lab (tests/lab/FUN_00588940.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00588940(void* self, void* /*edx*/, void* a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x0058A350, self, a1, a2);
    const uint32_t p = h2::rd<uint32_t>(self, 0x14);
    void* const sys = h2::gp(0x006A8C64);
    void* const s = h2::rdp(a1, 0x15);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys, 0x98), p);
    return h2::callThis<uint32_t>(0x0042BDC0, s, ref);
}

} // namespace h2::impl

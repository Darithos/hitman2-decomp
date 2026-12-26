// ZHM2CameraClass vtable slot 83 -- 0x004ED2B0 -- run the base initialiser, then look up a named property on the object at g_pSysInterface->0x98 + 0x1C4B (virtual method 34), convert the
// value it hands back and keep the result in this->0x19A.
//
//   uint32_t __thiscall ZHM2CameraClass_vf083(ZHM2CameraClass* this);          // plain RET; EAX = the result of 0x00424330 (also stored at this+0x19A)
//
// 0x0043E670(this /*ECX*/);                                  // __thiscall, no stack args, result ignored (EAX is overwritten by the next instruction)
// P = 0x00422270(sys->0x98 /*ECX*/);                         // `lea eax,[ecx+0x1c4b]; ret`: a full-EAX writer; P is an object with a vtable
// uint32_t local = 0;                                        // the 4-byte frame slot (push ecx)
// P.vf34(0x00684EB4, &local);                                // vtable +0x88, __thiscall, 2 stack args (RET 8); result ignored (EAX is overwritten by `mov eax,[g]`); writes `local`
// r = 0x00424330(sys->0x98 /*ECX, g_pSysInterface READ AGAIN*/, local);   // __thiscall, 1 stack arg; a full-EAX writer (0x00428470: mov eax,[esp+4] ... mov eax,[eax+0x54] / xor eax,eax)
// this->0x19A = r;  return r;
//
// Callee-EAX: only the result of 0x00424330 reaches EAX (it writes all of EAX on every path), so a plain call keeps it. The virtual call's result is not used.
// Stack buffer: `local` is the 4-byte slot the original reserves (`push ecx`); the callee gets its address.
// Global reads: 0x006A8C64 (pointer, read twice: before 0x00422270 and again before 0x00424330). Address of a global passed: 0x00684EB4 (gaddr, no access).
// Verified in the function lab (tests/lab/ZHM2CameraClass_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2CameraClass_vf083(void* self, void* /*edx*/) {
    uint32_t local;                                              // the original's 4-byte slot at [esp+4]; zeroed after the call to 0x0043E670 and before the virtual call
    h2::callThis<uint32_t>(0x0043E670, self);
    const void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const p = h2::callThis<const void*>(0x00422270, eng1);
    local = 0u;
    h2::vcall<uint32_t>(p, 34, h2::gaddr(0x00684EB4), &local);
    const uint32_t v = local;
    const void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng2, v);
    h2::wr<uint32_t>(self, 0x19A, r);
    return r;
}

} // namespace h2::impl

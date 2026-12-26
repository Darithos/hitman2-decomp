// ZActionArbiter vtable slot 7 -- 0x004633A0 -- call the ZGEOM base handler, then look a named value up through the scene COM object and store its geometry pointer in this+0x5C.
//
//   uint32_t __thiscall ZActionArbiter_vf007(ZActionArbiter* this);       // plain RET; EAX = the result of 0x00424330, also stored at this+0x5C
//
// 0x0043BC70(this);                                                      // ZGEOM_vf007, __thiscall, no stack args, result ignored (EAX is overwritten by the next global load)
// com = 0x00422270([[0x006A8C64] + 0x98] /*ECX*/);                        // GetSceneCom, returns this+0x1C4B of the engine object
// out = 0;                                                               // the original's one-dword local (`push ecx`, then `mov [esp+8],0`)
// com.vf34(0x006864A8 /*address of a .data string*/, &out);             // call [vtable+0x88], 2 stack args, result ignored
// r = 0x00424330([[0x006A8C64] + 0x98] /*ECX*/, out);                    // g_pSysInterface is RE-READ after the calls (two reads in total)
// this->0x5C = r;  return r;
// Callee-EAX: 0x00422270 is `lea eax,[ecx+0x1C4B]; ret`, 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470` (full EAX on both paths); the results of 0x0043BC70 (may leave EAX
// untouched) and of the virtual call are both overwritten before they could reach EAX at the `ret`.
// Globals: 0x006A8C64 (pointer, read twice). Address-of: 0x006864A8. Verified in the function lab (tests/lab/ZActionArbiter_vf007.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActionArbiter_vf007(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0043BC70, self);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const com = h2::callThis<const void*>(0x00422270, helper);
    uint32_t out[1] = {0};                                                   // the original's `push ecx` slot
    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x006864A8), static_cast<uint32_t*>(out));
    const uint32_t outValue = out[0];
    const void* const helper2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, helper2, outValue);
    h2::wr<uint32_t>(self, 0x5C, r);
    return r;
}

} // namespace h2::impl

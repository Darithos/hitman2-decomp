// CCutSequenceList_LoadInit2 -- 0x00490850 -- second load-time init of the cut-sequence list: ask the sub-object of the engine object (g_pSysInterface+0x98 -> 0x00422270) for a value by name,
// convert it with 0x00424330 and store the result at this+0x154.
//
//   uint32_t __thiscall CCutSequenceList_LoadInit2(void* this);        // plain RET, no stack argument; EAX = the result of 0x00424330 (also stored at this+0x154)
//
//   o = 0x00422270(sys->0x98);                          // __thiscall, plain RET: `lea eax,[ecx+0x1C4B] ; ret` (full EAX), returns a pointer to an object with a vtable
//   x = 0;                                              // one-dword local (the original reserves 4 bytes with `push ecx`)
//   o.vf34(0x00688840, &x);                             // call [edx+0x88] (0x88/4 = 34), 2 stack args (callee pops 8); result ignored (EAX is overwritten afterwards)
//   r = 0x00424330(sys->0x98, x);                       // __thiscall, 1 stack arg (`mov ecx,[ecx+4] ; jmp 0x00428470`, writes all of EAX on both its paths)
//   [this+0x154] = r;  return r;
//
// The global 0x006A8C64 is read twice, as the original. The local `x` is read after the virtual call (the callee may fill it in). 0x00688840 is the address of a .data string.
// Verified in the function lab (tests/lab/CCutSequenceList_LoadInit2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceList_LoadInit2(void* self, void* /*edx*/) {
    const void* const helper1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const o = h2::callThis<const void*>(0x00422270, helper1);
    volatile uint32_t x = 0;
    h2::vcall<uint32_t>(o, 34, reinterpret_cast<uint32_t>(h2::gaddr(0x00688840)), reinterpret_cast<uint32_t>(&x));
    const uint32_t v = x;
    const void* const helper2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, helper2, v);
    h2::wr<uint32_t>(self, 0x154, r);
    return r;
}

} // namespace h2::impl

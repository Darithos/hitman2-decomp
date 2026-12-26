// CCutSequenceProxy_LoadInit -- 0x00496E70 -- load-time init of the cut-sequence "proxy" event: look up two message ids through the engine object (0x004206E0 twice, ids stored as words at
// this+0x72 and this+0x74) and read a dword from the script record `a` (0x005C1430) into this+0x76.
//
//   uint32_t __thiscall CCutSequenceProxy_LoadInit(void* this, void* a);       // RET 4; EAX = the result of 0x005C1430 (also stored at this+0x76)
//
//   [this+0x72] (word) = (uint16_t)0x004206E0(sys->0x98, 0x0068882C, 0, 0x006886C0, 0xDD4);    // __thiscall, RET 0x10 (4 stack args)
//   [this+0x74] (word) = (uint16_t)0x004206E0(sys->0x98, 0x006887D0, 0, 0x006886C0, 0xDD5);    // the global is re-read for the second call
//   r = 0x005C1430(a);  [this+0x76] = r;  return r;                                            // __thiscall (ECX = a), plain RET, writes all of EAX
//
// Callee-EAX: the result of 0x005C1430 writes the whole of EAX on every path (checked in its asm: `mov eax,edx` before each ret). The strings are .data addresses.
// Verified in the function lab (tests/lab/CCutSequenceProxy_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceProxy_LoadInit(void* self, void* /*edx*/, void* a) {
    const void* const helper1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id1 = h2::callThis<uint32_t>(0x004206E0, helper1, reinterpret_cast<uint32_t>(h2::gaddr(0x0068882C)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x006886C0)), 0xDD4u);
    h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(id1));
    const void* const helper2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id2 = h2::callThis<uint32_t>(0x004206E0, helper2, reinterpret_cast<uint32_t>(h2::gaddr(0x006887D0)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x006886C0)), 0xDD5u);
    h2::wr<uint16_t>(self, 0x74, static_cast<uint16_t>(id2));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, a);
    h2::wr<uint32_t>(self, 0x76, r);
    return r;
}

} // namespace h2::impl

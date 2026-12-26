// ZActor::vf374 -- 0x004699F0 -- forward the argument, with the 16-bit value at this+0x527 (unaligned, zero-extended), to vf70.
//
//   uint32_t __thiscall ZActor_vf374(ZActor* this, uint32_t a);                                  // RET 4; EAX = the result of the vf70 call (callers use it)
//
// return this.vf70((uint16_t)this->0x527, a, 0);                                                  // CALL [EAX+0x118] directly followed by RET 4: its EAX passes straight through
// (It was `void` until 2026-10-11: the original returns vf70's EAX, so a hooked void version handed callers junk.)
// For the ZActor family vf70 is ZGEOM_vf070 (0x0043E4A0), whose own last call is vf67 (0x0043DF20, `mov eax,1` before its RET): in the game this is 1, in the lab it is scripted.
// Verified in the function lab (tests/lab/ZActor_vf374.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf374(void* self, void* /*edx*/, uint32_t a) {
    return h2::vcall<uint32_t>(self, 70, static_cast<uint32_t>(rd<uint16_t>(self, 0x527)), a, 0u);
}

} // namespace h2::impl

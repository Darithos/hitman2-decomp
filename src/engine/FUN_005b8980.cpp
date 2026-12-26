// FUN_005b8980 -- 0x005B8980 -- call this->vf4(0), then return the count field of the object at this+0xC: ([[this+0xC]+4] & 0x3FFFFFFF).
//
//   uint32_t __thiscall FUN_005b8980(void* this);                   // plain RET, no stack argument; caller 0x004168A0 in FUN_00416540 (`lea ecx,[esp+0x98] ; call`, EAX unused there)
//
//   this.vf4(0);                              // call [vt+0x10], ECX = this, one stack argument (the original does not clean up after it, so the slot pops 4); the result is dead
//   o = [this+0xC];                           // re-read AFTER the call (the slot may have replaced the object)
//   return [o+4] & 0x3FFFFFFF;                // `and eax,0x3FFFFFFF`: all of EAX is written on the only path
//
// Verified in the function lab (tests/lab/FUN_005b8980.cpp; the vf4 mock swaps the object at +0xC to prove the re-read). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b8980(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 4, 0u);
    const void* const o = h2::rdp(self, 0xC);
    return h2::rd<uint32_t>(o, 4) & 0x3FFFFFFFu;
}

} // namespace h2::impl

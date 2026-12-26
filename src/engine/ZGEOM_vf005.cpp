// ZGEOM vtable slot 5 -- 0x0043BBF0 -- save: write this->0x14 and the dword at (this->0x10)->0x18 (0 when there is no this->0x10 or it holds 0) to the save game.
//
//   uint32_t __thiscall ZGEOM_vf005(ZGEOM* this, ZSaveGame* save);                    // RET 4; EAX = (result of the 2nd 0x0042BDC0 call & 0xFFFFFF00) | 1
//
// save << this->0x14;                                           (0x0042BDC0, __thiscall on the save game, one stack arg; it returns the save game pointer)
// v = 0;  if (p = this->0x10) { if (q = p->0x18) v = q; }       (this->0x10 is read AFTER the first call)
// save << v;
// return (that last call's EAX & 0xFFFFFF00) | 1;               (the original ends in `mov al, 1`: only AL is written, bits 8..31 are the call's)
//
// Verified in the function lab (tests/lab/ZGEOM_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf005(void* self, void* /*edx*/, void* save) {
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x14));
    uint32_t v = 0;
    void* const p = rdp(self, 0x10);
    if (p != nullptr) {
        const uint32_t q = rd<uint32_t>(p, 0x18);
        if (q != 0) v = q;
    }
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, save, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// ZGEOM::vf016 -- 0x0043BA90 -- set or clear bit 0 of the flags dword of the object at this->0x10 (created on demand when setting).
//
//   uint32_t __thiscall ZGEOM_vf016(ZGEOM* this, bool set);                                          // RET 4; returns the EAX the original leaves (callers use it)
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   set path (low byte of the argument != 0): the existing this->0x10 when it was non-null, else the full result of the vf17 call (object created);
//   clear path (low byte == 0): the original only does `MOV AL,[ESP+4]` (= 0), so EAX = (caller's EAX at entry & 0xFFFFFF00).
//
// if (set) { if (!this->0x10) this.vf17();  this->0x10->0x18 |= 1; }  else if (this->0x10) this->0x10->0x18 &= ~1;
// Only the low byte of the argument is tested (MOV AL,[ESP+4]). After vf17 the original dereferences this->0x10 without re-checking it.
// Verified in the function lab (tests/lab/ZGEOM_vf016.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf016(void* self, uint32_t entryEax, bool set) {
    if (set) {
        uint32_t eax = rd<uint32_t>(self, 0x10);
        if (eax == 0) eax = h2::vcall<uint32_t>(self, 17);
        void* const p = rdp(self, 0x10);
        wr<uint32_t>(p, 0x18, rd<uint32_t>(p, 0x18) | 1u);
        return eax;
    }
    void* const p = rdp(self, 0x10);
    if (p != nullptr) wr<uint32_t>(p, 0x18, rd<uint32_t>(p, 0x18) & 0xFFFFFFFEu);
    return entryEax & 0xFFFFFF00u;                                    // MOV AL,0 : the upper 24 bits are the caller's
}

} // namespace h2::impl

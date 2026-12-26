// ZTreeGroup::vf197 -- 0x00456F50 -- destroy the five child objects held in the (unaligned) dword fields at this+0x5D .. +0x6D and clear the fields.
//
//   uint32_t __thiscall ZTreeGroup_vf197(ZTreeGroup* this);                                           // RET; returns the EAX the original leaves (callers use it)
//
// for (off = 0x5D; off < 0x71; off += 4) { o = this->off;  if (o) { o.vf10(1);  this->off = 0; } }       // vf10(1) = destroy
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   EAX is only written by the vf10(1) calls, so it is the FULL result of the LAST vf10(1) call that was made (null fields do not touch it);
//   when all five fields are null no call is made and EAX is the caller's EAX at entry (entryEax).
// Verified in the function lab (tests/lab/ZTreeGroup_vf197.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf197(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    for (uintptr_t off = 0x5D; off < 0x5D + 5 * 4; off += 4) {
        void* const obj = rdp(self, off);
        if (obj != nullptr) {
            eax = h2::vcall<uint32_t>(obj, 10, 1u);
            wr<uint32_t>(self, off, 0);
        }
    }
    return eax;
}

} // namespace h2::impl

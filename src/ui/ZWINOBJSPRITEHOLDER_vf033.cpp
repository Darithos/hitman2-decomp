// ZWINOBJSPRITEHOLDER::vf033 -- 0x005AEF80 -- destroy the object at this->0x24, clear the three fields, then release the whole node list (as vf003).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf033(ZWINOBJSPRITEHOLDER* this);                         // RET; callers read EAX (see below)
//
// o = this->0x24;  if (o) r = o.vf0(1);                                                                // vf0(1) = destroy
// n = this->4;  this->0x24 = 0;  this->0x1C = 0;  this->0x20 = 0;
// while (n) { next = n->4;  r = this.vf25(n);  n = next; }
// this->0x14 = 0;  this->4 = 0;
// return r;                                                                                           // r starts as the caller's EAX on entry
// EAX at return (eax_task.md audit): the result of the LAST call made:
//   non-empty list                       : the last vf25 call (the `mov eax,edi` before each call is overwritten);
//   empty list and this->0x24 != 0       : the vf0(1) call on the object at this->0x24;
//   empty list and this->0x24 == 0       : EAX is never written, so it is the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX
//                                          into EDX for the functions whose second parameter is named `entryEax`).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf033.cpp), EAX compared on every path. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf033(void* self, uint32_t entryEax) {
    uint32_t result = entryEax;
    void* const obj = rdp(self, 0x24);
    if (obj != nullptr) result = h2::vcall<uint32_t>(obj, 0, 1u);
    void* node = rdp(self, 0x4);
    wr<uint32_t>(self, 0x24, 0);
    wr<uint32_t>(self, 0x1C, 0);
    wr<uint32_t>(self, 0x20, 0);
    while (node != nullptr) {
        void* const next = rdp(node, 0x4);
        result = h2::vcall<uint32_t>(self, 25, node);
        node = next;
    }
    wr<uint32_t>(self, 0x14, 0);
    wr<uint32_t>(self, 0x4, 0);
    return result;
}

} // namespace h2::impl

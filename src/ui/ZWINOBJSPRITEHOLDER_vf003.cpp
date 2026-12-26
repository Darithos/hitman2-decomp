// ZWINOBJSPRITEHOLDER::vf003 -- 0x005ADF70 -- release every node of the singly linked list at this->4 through vf25, then empty the list.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf003(ZWINOBJSPRITEHOLDER* this);                         // RET; callers read EAX (see below)
//
// for (n = this->4; n; n = next) { next = n->4;  r = this.vf25(n); }                                  // `next` is read before the call
// this->0x14 = 0;  this->4 = 0;
// return r;                                                                                           // or the caller's EAX on entry when the list was empty
// EAX at return (eax_task.md audit):
//   non-empty list : the result of the LAST vf25 call (the original passes it straight through; the `mov eax,esi` before each call is overwritten);
//   empty list     : EAX is never written, so it is the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX into EDX for the
//                    functions whose second parameter is named `entryEax`).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf003.cpp), EAX compared with 0..5 nodes. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf003(void* self, uint32_t entryEax) {
    uint32_t result = entryEax;
    void* node = rdp(self, 0x4);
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

// ZActor vtable slot 203 -- 0x0046A610 -- when the low byte of a1 is non-zero, run three virtual calls (vf366(1) / vf367 / vf243), then always forward the three arguments to 0x00470740.
//
//   uint32_t __thiscall ZActor_vf203(ZActor* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = the result of the LAST call (0x00470740), see below
//
// if ((uint8_t)a1 != 0) {                                      // test bl,bl: only the LOW BYTE of a1 decides
//     if (*(uint8_t*)(this + 0x66F) != 0) {
//         if (*(uint32_t*)(this + 0x5AD) != 0)                 // an UNALIGNED dword load (`mov eax,[esi+0x5ad]`)
//             this.vf366(1);                                   // call [vt+0x5B8]
//         this.vf367();                                        // call [vt+0x5BC]
//     }
//     this.vf243();                                            // call [vt+0x3CC]
// }
// return callThis(0x00470740, this, a1, a2, a3);               // the FULL a1 dword (EBX) is forwarded, not just its low byte; RET 12
//
// EAX AT THE RET: the result of 0x00470740 passes straight through (the vf results are overwritten by the later loads and the final call). 0x00470740 itself always writes EAX
// (its `mov al,bl` completes a previously written EAX), so it never hands the caller's EAX back and no entryEax / preload thunk is needed.
// Each vcall re-reads the vtable pointer ([esi]) right before the call, as the original does. Verified in the function lab (tests/lab/ZActor_vf203.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf203(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (static_cast<uint8_t>(a1) != 0) {
        if (rd<uint8_t>(self, 0x66F) != 0) {
            if (rd<uint32_t>(self, 0x5AD) != 0u) h2::vcall<uint32_t>(self, 366, 1u);
            h2::vcall<uint32_t>(self, 367);
        }
        h2::vcall<uint32_t>(self, 243);
    }
    return h2::callThis<uint32_t>(0x00470740, self, a1, a2, a3);
}

} // namespace h2::impl

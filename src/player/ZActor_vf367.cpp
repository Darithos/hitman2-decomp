// ZActor vtable slot 367 -- 0x00469880 (also ZTRACKLNKHM2) -- a state-machine step: a 4-entry jump table on this+0x670 selects a virtual "enter state" call, then (unless this+0x5AD is set)
// fetches the actor's position/matrix through virtual calls, copies the position into this+0x57C.. and pushes it back through vtable slot 32.
//
//   uint32_t __thiscall ZActor_vf367(ZActor* this);    // plain RET; EAX = see below
//
//   sel = [this+0x670];                                     // EAX = sel from here on
//   switch (sel) {                                          // `cmp eax,3; ja common; jmp [eax*4+0x469958]` (table read from the exe: 4 targets)
//     case 0: if ([this+0x5AD] != 0) goto end;  eax = this->vf371(0);        break;   // +0x5CC (0x00469990, RET 4)
//     case 1: eax = this->vf372(0);                                          break;   // +0x5D0 (0x004699B0, RET 4)
//     case 2: eax = this->vf373([this+0x67A]);                               break;   // +0x5D4 (0x004699D0, RET 4)
//     case 3: eax = this->vf374(0);                                          break;   // +0x5D8 (0x004699F0, RET 4), falls into common
//     default: break;                                                                  // sel > 3: common with EAX = sel
//   }
//   common: if ([this+0x5AD] == 0) {                        // dword compare, re-read after the call above
//       [this+0x66F] = 0;                                   // byte store, BEFORE the vf33 call
//       this->vf33(&B, &A);                                 // +0x84 (0x00465360, RET 8): first arg (last pushed) = &B = frame+0xC, second = &A = frame+0x0
//       this->vf362(&A, 1);                                 // +0x5A8 (0x00466040, RET 8)
//       [this+0x580] = A[1];  [this+0x584] = A[2];  [this+0x57C] = A[0];
//       eax = this->vf32(&B, &A);                           // +0x80 (0x00465400 = ZActor_vf032, RET 8): a1 = &B (9-dword matrix), a2 = &A (3 floats)
//   }
//   end: [this+0x56C] = 0;  [this+0x568] = 0;  return eax;
//
// EAX at the RET: sel (case 0 with the flag set, or sel > 3 with the flag set), the vf371..vf374 result (flag set after that call), or the vf32 result. Every target here is a method of `this`'s
// own class family (ZActor + ZTRACKLNKHM2 hold the only vtables with this thunk) and statically writes ALL of EAX on every path (tools/audit_callee_eax.py "not leaky": 0x00469990 / 0x004699B0 /
// 0x004699D0 / 0x004699F0 / 0x00465360 / 0x00466040; 0x00465400's result never depends on the EAX it is entered with), so plain vcalls return the original's EAX; no preload thunk is needed.
// R2: A and B live in the original's 0x30-byte frame region (`sub esp,0x30`): A = frame+0, B = frame+0xC (E-0x30 and E-0x24 from the entry ESP). A callee handed &B may write up to 0x24 bytes (to the
// end of the frame region: the matrix read by vf032 is 9 dwords), one handed &A up to 0x30: `volatile uint32_t frame[12]` with the same relative addresses.
// Unchecked by the lab: the callees themselves (mocked; the real vf33 / vf362 writes into A / B are assumed to stay inside the frame region).
// Verified in the function lab (tests/lab/ZActor_vf367.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf367(void* self, void* /*edx*/) {
    uint32_t eax = h2::rd<uint32_t>(self, 0x670);
    switch (eax) {
        case 0:
            if (h2::rd<uint32_t>(self, 0x5AD) != 0u) goto end;
            eax = h2::vcall<uint32_t>(self, 371, 0u);
            break;
        case 1:
            eax = h2::vcall<uint32_t>(self, 372, 0u);
            break;
        case 2:
            eax = h2::vcall<uint32_t>(self, 373, h2::rd<uint32_t>(self, 0x67A));
            break;
        case 3:
            eax = h2::vcall<uint32_t>(self, 374, 0u);
            break;
        default:
            break;
    }
    if (h2::rd<uint32_t>(self, 0x5AD) == 0u) {
        volatile uint32_t frame[12];                       // the original's 0x30-byte local region
        const uint32_t A = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&frame[0]));
        const uint32_t B = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&frame[3]));
        h2::wr<uint8_t>(self, 0x66F, 0u);
        h2::vcall<uint32_t>(self, 33, B, A);
        h2::vcall<uint32_t>(self, 362, A, 1u);
        const uint32_t y = frame[1];
        const uint32_t z = frame[2];
        const uint32_t x = frame[0];
        h2::wr<uint32_t>(self, 0x580, y);
        h2::wr<uint32_t>(self, 0x584, z);
        h2::wr<uint32_t>(self, 0x57C, x);
        eax = h2::vcall<uint32_t>(self, 32, B, A);
    }
end:
    h2::wr<uint32_t>(self, 0x56C, 0u);
    h2::wr<uint32_t>(self, 0x568, 0u);
    return eax;
}

} // namespace h2::impl

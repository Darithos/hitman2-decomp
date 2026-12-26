// ZBoid vtable slot 87 -- 0x004F6EC0 -- message filter: if arg1 (low 16 bits) is the id RegisterZMsg(0x686740, 0, 0x68C634, 0x40D) call this.vf204(arg2), else if it equals
// RegisterZMsg(0x68C658, 0, 0x68C634, 0x411) call this.vf203(arg2); in both cases finish with 0x0043E7D0(arg1, arg2).
//
//   uint32_t __thiscall ZBoid_vf087(ZBoid* this, uint32_t id, uint32_t arg);       // RET 8; EAX = the result of 0x0043E7D0 (0 in the real game)
//
// helper = g_pSysInterface->0x98;                                  // global POINTER, read unchecked; it is RE-READ before the second RegisterZMsg (the original loads it twice)
// if ((uint16_t)id == (uint16_t)0x004206E0(helper, 0x686740, 0, 0x68C634, 0x40D)) {    // __thiscall, 4 stack args (RET 0x10); result: AX (cmp di,ax)
//     this.vf204(arg);                                             // call [vt+0x330]
//     return 0x0043E7D0(id, arg);                                  // __stdcall, 2 args (RET 8); the real one is `xor eax,eax` after a call: full EAX = 0
// }
// helper = g_pSysInterface->0x98;
// if ((uint16_t)id == (uint16_t)0x004206E0(helper, 0x68C658, 0, 0x68C634, 0x411)) this.vf203(arg);   // call [vt+0x32C]
// return 0x0043E7D0(id, arg);
//
// 0x00686740 / 0x0068C634 / 0x0068C658 are addresses of globals (string data) passed to the callee: h2::gaddr. EAX AT THE RET = the result of 0x0043E7D0 (it writes EAX before
// returning), the vf204 / vf203 results are dropped, the RegisterZMsg result is only compared in AX. Global read: 0x006A8C64 (pointer, twice).
// Verified in the function lab (tests/lab/ZBoid_vf087.cpp). Not hooked into the game.
// 2026-11-18: 0x0043E7D0 is __thiscall. The original leaves ECX = this for it (`mov ecx,esi` before both calls) and the callee uses it (0x0043E7D0 hands ECX on to 0x0043E820, which reads [ecx+0x10];
// 0x004704A0 hands it on to 0x0047C440). Read before as __stdcall without a receiver, with a mock that never looked at ECX (tools/audit_this_calls.py). Comments below that say
// `__stdcall` / `no ECX` for this callee are the old reading.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t addrBits(uintptr_t a) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(a))); }
}

uint32_t __fastcall ZBoid_vf087(void* self, void* /*edx*/, uint32_t id, uint32_t arg) {
    const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x004206E0, helper, addrBits(0x00686740), 0u, addrBits(0x0068C634), 0x40Du);
    if (static_cast<uint16_t>(id) == static_cast<uint16_t>(r1)) {
        h2::vcall<uint32_t>(self, 204, arg);
        return h2::callThis<uint32_t>(0x0043E7D0, self, id, arg);
    }
    helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r2 = h2::callThis<uint32_t>(0x004206E0, helper, addrBits(0x0068C658), 0u, addrBits(0x0068C634), 0x411u);
    if (static_cast<uint16_t>(id) == static_cast<uint16_t>(r2)) h2::vcall<uint32_t>(self, 203, arg);
    return h2::callThis<uint32_t>(0x0043E7D0, self, id, arg);
}

} // namespace h2::impl

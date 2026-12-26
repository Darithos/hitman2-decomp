// ZGateLightSquareSpotMaster vtable slot 137 -- 0x4445E0 -- for every geometry reference in the list object at this+0x1C, resolve it through g_pSysInterface->0x98 (GeomRefToPtr 0x00424330) and call
// vf137(arg) on the object behind it; then finish with 0x443510(this, arg).
//
//   uint32_t __thiscall ZGateLightSquareSpotMaster_vf137(ZGateLightSquareSpotMaster* this, uint32_t arg);     // RET 4; EAX = the result of 0x443510 (the last call), see below
//
// list = this->0x1C;
// if (list != 0) {
//     uint32_t it[3];                                    // 12-byte iterator state = the whole 0xC frame the original reserves (sub esp,0xC); the callees may write all of it
//     list.vf18(it);                                     // slot 18 (0x48): result ignored, fills the iterator
//     e = this->0x1C.vf20(it);                           // slot 20 (0x50): the next reference in EAX, the cursor in it[0]; this->0x1C is RE-READ before every call
//     while (it[0] != 0) {
//         obj = 0x00424330([g_pSysInterface + 0x98] /*ECX*/, e);   // GeomRefToPtr, __thiscall, 1 stack arg; g_pSysInterface is re-read in every iteration (unchecked pointer global)
//         if (obj != 0) obj.vf137(arg);          // call [vtable+0x224], 1 stack arg (RET 4), the argument is the raw dword
//         e = this->0x1C.vf20(it);
//     }
// }
// return 0x443510(this, arg);                          // __thiscall, 1 stack arg (RET 4): the last call, its result is the full EAX
//
// Callee-EAX: the slot-18/20 targets (0x0043BDC0/0x0043BD10 and 0x005AE270/0x005AE2D0) and 0x443510 write the full EAX on every path (tools/audit_callee_eax.py `leaky()` finds none), and the
// results of the slot-137 call and of the slot-18 call are ignored, so plain calls are exact. Global read: 0x006A8C64 (pointer, used unchecked).
// Verified in the function lab (tests/lab/ZGateLightSquareSpotMaster_vf137.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGateLightSquareSpotMaster_vf137(void* self, void* /*edx*/, uint32_t arg) {
    // The original reserves exactly 12 bytes (sub esp,0xC); the iterator state sits in them and vf18 / vf20 may write all of it.
    uint32_t it[3] = {0, 0, 0};
    void* const list = rdp(self, 0x1C);
    if (list != nullptr) {
        h2::vcall<uint32_t>(list, 18, it);
        uint32_t e = h2::vcall<uint32_t>(rdp(self, 0x1C), 20, it);
        while (it[0] != 0) {
            const void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
            void* const obj = h2::callThis<void*>(0x00424330, engine, e);
            if (obj != nullptr) h2::vcall<uint32_t>(obj, 137, arg);
            e = h2::vcall<uint32_t>(rdp(self, 0x1C), 20, it);
        }
    }
    return h2::callThis<uint32_t>(0x443510, self, arg);
}

} // namespace h2::impl

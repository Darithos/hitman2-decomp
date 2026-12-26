// ZBoid vtable slot 210 -- 0x004F7BA0 -- create something through the manager at g_pSysInterface->0x189C and remember an update value in the resulting engine object.
//
//   uint32_t __thiscall ZBoid_vf210(ZBoid* this, uint32_t a1, uint32_t a2);          // RET 8; EAX = the result of 0x00441320 (0 on the two early exits)
//
// mgr = [0x006A8C64]->0x189C;  if (mgr == 0) return 0;                  // g_pSysInterface (global POINTER, used unchecked; this one is TESTED). EAX = 0 (xor eax,eax)
// v = mgr.vf24(this->0x121, a1);  if (v == 0) return 0;                 // vtable +0x60 of mgr, 2 stack args (first = [this+0x121], second = a1)
// p = this->0x8;
// obj = this.vf9();                                                     // vtable +0x24 of THIS, NO stack args (`mov eax,[esi]; call [eax+0x24]`); the six pushes before it belong to 0x00441320
// res = 0x00441320(obj /*ECX*/, p, p + 0x24, v, 0, 0, 0);               // __thiscall, 6 stack args (RET 0x18)
// if (res != 0) {
//     e = 0x004242C0(res);                                              // __stdcall, 1 stack arg (RET 4; ECX is overwritten by the callee; the original sets ECX = [0x006A8C64]->0x98, a dead read)
//     if (e != 0) { old = e->0x5C; e->0x58 = a2 - old; e->0x5C = a2; }
// }
// return res;                                                           // EAX = ESI = the 0x00441320 result
// Callee-EAX: the returned EAX is 0x00441320's (writes the full EAX on every path; audit: not leaky) so a plain call is exact. vf9 (0x0043EDE0 / 0x005AE0D0), vf24 and 0x004242C0 results are
// consumed as full registers (ECX / test / pointer); the audit finds none of the slot-9 / slot-24 targets leaky.
// Global read: 0x006A8C64 (pointer, read 1x for mgr; the dead second read of +0x98 is not reproduced: it has no observable effect). Verified in the function lab (tests/lab/ZBoid_vf210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoid_vf210(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const mgr = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (mgr == nullptr) return 0u;
    const uint32_t k = h2::rd<uint32_t>(self, 0x121);
    const uint32_t v = h2::vcall<uint32_t>(mgr, 24, k, a1);
    if (v == 0) return 0u;
    const uint32_t p = h2::rd<uint32_t>(self, 0x8);
    void* const obj = h2::vcall<void*>(self, 9);
    const uint32_t res = h2::callThis<uint32_t>(0x00441320, obj, p, p + 0x24u, v, 0u, 0u, 0u);
    if (res != 0) {
        void* const e = h2::callStd<void*>(0x004242C0, res);
        if (e != nullptr) {
            const uint32_t old = h2::rd<uint32_t>(e, 0x5C);
            h2::wr<uint32_t>(e, 0x58, a2 - old);
            h2::wr<uint32_t>(e, 0x5C, a2);
        }
    }
    return res;
}

} // namespace h2::impl

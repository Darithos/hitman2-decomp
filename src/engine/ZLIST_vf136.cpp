// ZLIST vtable slot 136 -- 0x004455A0 -- base implementation first, then for every child of the list at this+0x18 whose reference the argument object does NOT already know
// (its vf10 returns 0), let the resolved child object handle (a1, a2) (its vf116).
//
//   uint32_t __thiscall ZLIST_vf136(ZLIST* this, void* a1, uint32_t a2);       // RET 8; EAX: see below
//
// r = 0x0043E8B0(this, a1, a2);                                  // ZGEOM::vf116: __thiscall, 2 stack args (RET 8); the result is EAX if the list is missing
// lst = this->0x18;  if (!lst) return r;
// uint32_t iter[3];                                              // 12-byte local iterator (`sub esp,0xc`)
// lst->vf18(iter);                                               // vtable +0x48, __thiscall, RET 4: begin
// ref = this->0x18'->vf20(iter);                                 // vtable +0x50, RET 4: next; returns the child reference (kept in ESI); this->0x18 is RE-READ
// while (iter[0] != 0) {                                         // the FIRST iterator dword says "valid" (and `mov eax,[esp+0x10]` leaves EAX = that value = 0 at the exit)
//     if (a1->vf10(ref) == 0) {                                  // vtable +0x28 of the argument object, __thiscall, RET 4; the whole EAX is tested
//         engine = [0x006A8C64]->0x98;                           // g_pSysInterface is a global POINTER, read here (once per executed iteration)
//         obj = 0x00424330(engine, ref);                         // GeomRefToPtr: __thiscall, 1 stack arg (RET 4)
//         if (obj) obj->vf116(a1, a2);                           // vtable +0x1D0, RET 8; result ignored
//     }
//     ref = this->0x18'->vf20(iter);
// }
// return 0;
// EAX AT THE RET: the result of 0x0043E8B0 when this->0x18 is null, else 0 (`mov eax,[esp+0x10]` read the zero iterator dword that ended the loop).
// Callee-EAX: 0x0043E8B0 starts with `mov eax,[edi+0xC]` and tools/audit_callee_eax.py finds it non-leaky (full write on every path); vf10 / vf20 / vf116 results are tested or ignored.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZLIST_vf136.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIST_vf136(void* self, void* /*edx*/, void* a1, uint32_t a2) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043E8B0, self, a1, a2);
    const void* lst = h2::rdp(self, 0x18);
    if (lst == nullptr) return r;
    uint32_t iter[3] = {0u, 0u, 0u};                                                // the original's 12-byte frame slot (sub esp,0xC)
    h2::vcall<uint32_t>(lst, 0x48 / 4, iter);
    lst = h2::rdp(self, 0x18);
    uint32_t ref = h2::vcall<uint32_t>(lst, 0x50 / 4, iter);
    while (*reinterpret_cast<volatile uint32_t*>(&iter[0]) != 0) {
        if (h2::vcall<uint32_t>(a1, 0x28 / 4, ref) == 0) {
            const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const void* const obj = h2::callThis<const void*>(0x00424330, engine, ref);
            if (obj != nullptr) h2::vcall<uint32_t>(obj, 0x1D0 / 4, a1, a2);
        }
        lst = h2::rdp(self, 0x18);
        ref = h2::vcall<uint32_t>(lst, 0x50 / 4, iter);
    }
    return 0u;
}

} // namespace h2::impl

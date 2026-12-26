// ZLIST vtable slot 74 -- 0x004451B0 -- forward the call to the base implementation, then to every child object of the list that is stored at this+0x18.
//
//   uint32_t __thiscall ZLIST_vf074(ZLIST* this, uint32_t a1, uint32_t a2, uint32_t a3);       // RET 0xC; EAX = the result of the LAST call (see below)
//
// r = 0x0043E4E0(this, a1, a2, a3);                              // ZGEOM::vf074 (a `mov eax,[ecx]; jmp [eax+0x118]` thunk): __thiscall, 3 stack args (RET 0xC)
// lst = this->0x18;  if (!lst) return r;                         // the child iterator object (a ZLNKOBJ list); this->0x18 is RE-READ before every call through it
// uint32_t iter[3];                                              // a 12-byte local iterator (`sub esp,0xc`), filled by the callees
// lst->vf18(iter);                                               // vtable +0x48, __thiscall, RET 4: begin
// r = lst'->vf20(iter);                                          // vtable +0x50, RET 4: next; returns the child reference (ECX is `this->0x18` re-read)
// while (iter[0] != 0) {                                         // `mov ecx,[esp+0x10]; test ecx,ecx`: the FIRST iterator dword says "valid"
//     engine = [0x006A8C64]->0x98;                               // g_pSysInterface is a global POINTER, re-read in every iteration
//     obj = 0x00424330(engine, r);                               // GeomRefToPtr: __thiscall, 1 stack arg (RET 4); a full write of EAX
//     if (obj) obj->vf74(a1, a2, a3);                            // vtable +0x128, RET 0xC; result ignored
//     r = this->0x18'->vf20(iter);
// }
// return r;
// EAX AT THE RET: the result of 0x0043E4E0 when this->0x18 is null, else the result of the last vf20 call (nothing else writes EAX afterwards).
// Callee-EAX: 0x0043E4E0 writes EAX (the vtable pointer) before its tail `jmp`, vf20 has no leaky target (tools/audit_callee_eax.py), 0x00424330 / vf74 results are not returned.
// Global read: 0x006A8C64 (pointer, once per loop iteration). Verified in the function lab (tests/lab/ZLIST_vf074.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIST_vf074(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t r = h2::callThis<uint32_t>(0x0043E4E0, self, a1, a2, a3);
    const void* lst = h2::rdp(self, 0x18);
    if (lst == nullptr) return r;
    uint32_t iter[3] = {0u, 0u, 0u};                                                // the original's 12-byte frame slot (sub esp,0xC)
    h2::vcall<uint32_t>(lst, 0x48 / 4, iter);
    lst = h2::rdp(self, 0x18);
    r = h2::vcall<uint32_t>(lst, 0x50 / 4, iter);
    while (*reinterpret_cast<volatile uint32_t*>(&iter[0]) != 0) {
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const obj = h2::callThis<const void*>(0x00424330, engine, r);
        if (obj != nullptr) h2::vcall<uint32_t>(obj, 0x128 / 4, a1, a2, a3);
        lst = h2::rdp(self, 0x18);
        r = h2::vcall<uint32_t>(lst, 0x50 / 4, iter);
    }
    return r;
}

} // namespace h2::impl

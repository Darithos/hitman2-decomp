// ZLIST vtable slot 134 -- 0x00445430 -- walk the child list stored at this+0x1C and call vf70(word, a1, 0) on every child object that resolves, with the word taken from the
// iterator element (+4 or +6, chosen by the low byte of the second argument).
//
//   uint32_t __thiscall ZLIST_vf134(ZLIST* this, uint32_t a1, uint32_t useFirst);       // RET 8; `entryEax` = the caller's EAX at the call; EAX: see below
//
// lst = this->0x1C;  if (!lst) return entryEax;                  // nothing written to EAX on this path: the caller's EAX comes back (entryEax)
// uint32_t iter[3];                                              // 12-byte local iterator (`sub esp,0xc`)
// lst->vf18(iter);                                               // vtable +0x48, __thiscall, RET 4: begin
// e = this->0x1C'->vf21(iter);                                   // vtable +0x54, RET 4: next; returns a pointer to the element (0 = end); this->0x1C is RE-READ
// while (e) {                                                    // element: dword reference at +0, words at +4 and +6
//     engine = [0x006A8C64]->0x98;                               // g_pSysInterface is a global POINTER, re-read in every iteration
//     obj = 0x00424330(engine, e->0);                            // GeomRefToPtr: __thiscall, 1 stack arg (RET 4)
//     if (obj) obj->vf70((uint32)(low byte of useFirst ? e->word4 : e->word6), a1, 0);       // vtable +0x118, RET 0xC; the word is zero-extended (`xor eax,eax; mov ax,..`)
//     e = this->0x1C'->vf21(iter);
// }
// return 0;                                                      // the loop ends on a vf21 result of 0, which is still in EAX
// EAX AT THE RET: entryEax (null list) or 0 (the last vf21 returned 0). The vf70 result is ignored and overwritten.
// Callee-EAX: nothing is passed through (the only EAX at a ret is the tested-zero result of vf21, or the untouched entry EAX).
// Global read: 0x006A8C64 (pointer, once per loop iteration). Verified in the function lab (tests/lab/ZLIST_vf134.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIST_vf134(void* self, uint32_t entryEax, uint32_t a1, uint32_t useFirst) {
    const void* lst = h2::rdp(self, 0x1C);
    if (lst == nullptr) return entryEax;
    uint32_t iter[3] = {0u, 0u, 0u};                                                // the original's 12-byte frame slot (sub esp,0xC)
    h2::vcall<uint32_t>(lst, 0x48 / 4, iter);
    lst = h2::rdp(self, 0x1C);
    const void* e = h2::vcall<const void*>(lst, 0x54 / 4, iter);
    const uint8_t bl = static_cast<uint8_t>(useFirst);
    while (e != nullptr) {
        const uint32_t ref = h2::rd<uint32_t>(e, 0);
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const obj = h2::callThis<const void*>(0x00424330, engine, ref);
        if (obj != nullptr) {
            const uint32_t w = bl ? static_cast<uint32_t>(h2::rd<uint16_t>(e, 4)) : static_cast<uint32_t>(h2::rd<uint16_t>(e, 6));
            h2::vcall<uint32_t>(obj, 0x118 / 4, w, a1, 0u);
        }
        lst = h2::rdp(self, 0x1C);
        e = h2::vcall<const void*>(lst, 0x54 / 4, iter);
    }
    return 0u;
}

} // namespace h2::impl

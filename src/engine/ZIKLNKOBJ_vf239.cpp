// ZIKLNKOBJ vtable slot 239 -- 0x004709E0 -- is there an entry in the link list (this+0x1F1) with id `a1`? (a1 == -1: is the list non-empty?)  Result in AL.
//
//   bool/uint32_t __thiscall ZIKLNKOBJ_vf239(ZIKLNKOBJ* this, uint32_t a1);      // RET 4; AL = 0/1, EAX bits 8..31: see below
//
//   list = *(void**)(this + 0x1F1);
//   if (a1 == 0xFFFFFFFF) {
//       if (list == 0) goto none;
//       c = list->vf5();                                       // +0x14: count, no args
//       return (c & 0xFFFFFF00) | (c != 0);                    // `test eax,eax ; setnz al`: the upper 24 bits of the count result stay in EAX
//   }
//   if (list == 0) goto none;
//   uint32_t it[3];  list->vf18(it);                           // +0x48: begin(it)
//   list = *(void**)(this + 0x1F1);  e = list->vf20(it);       // +0x50: next(it) -> the entry object itself (not a slot)
//   for (;;) {
//       if (it[0] == 0) goto none_e;                           // `mov ecx,[esp+8] ; test ecx,ecx ; jz` -- the iterator word, tested BEFORE the entry is used
//       v = e->vf1();                                          // +4, no args
//       if (v == a1) return (v & 0xFFFFFF00) | 1;              // `mov al,1`: EAX = a1 with the low byte replaced
//       list = *(void**)(this + 0x1F1);  e = list->vf20(it);   // re-read the list, next entry
//   }
//   none:   return entryEax & 0xFFFFFF00;                      // `xor al,al` with no write to EAX before (the caller's EAX)
//   none_e: return e & 0xFFFFFF00;                             // `xor al,al` after the vf20 call: EAX = its result with the low byte cleared
//
// EAX (R1): only AL is defined by the contract, but the original leaves specific upper bits (see above), so the full EAX is reproduced; the no-list paths need the CALLER's EAX
// (`uint32_t entryEax` second parameter, the hook stub passes the caller's EAX in EDX). The virtual results (count, vf20, vf1) come from slots that are not leaky for any class
// (tools/audit_callee_eax.py) so their EAX is a full write and is used as returned.
// R2: the iterator buffer is 12 bytes (`sub esp,0xC`, `lea eax,[esp+8]`); the mocks write all of it. The loop ends when the iterator word is 0 (a mock script ends it in a few laps).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf239.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf239(void* self, uint32_t entryEax, uint32_t a1) {
    void* list = rdp(self, 0x1F1);
    if (a1 == 0xFFFFFFFFu) {
        if (list == nullptr) return entryEax & 0xFFFFFF00u;
        const uint32_t cnt = h2::vcall<uint32_t>(list, 5);
        return (cnt & 0xFFFFFF00u) | (cnt != 0u ? 1u : 0u);
    }
    if (list == nullptr) return entryEax & 0xFFFFFF00u;
    volatile uint32_t it[3];                                               // written by the callees, read back below
    h2::vcall<uint32_t>(list, 18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)));
    list = rdp(self, 0x1F1);
    uint32_t e = h2::vcall<uint32_t>(list, 20, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)));
    for (;;) {
        if (it[0] == 0u) return e & 0xFFFFFF00u;
        const uint32_t v = h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(e)), 1);
        if (v == a1) return (v & 0xFFFFFF00u) | 1u;
        list = rdp(self, 0x1F1);
        e = h2::vcall<uint32_t>(list, 20, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)));
    }
}

} // namespace h2::impl

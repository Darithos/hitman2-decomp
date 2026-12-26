// ZIKLNKOBJ vtable slot 5 -- 0x004701D0 -- save the object to a stream: header via 0x0047C0E0, six fields, two sub-blocks, then the link list (count + every entry's id and its own save).
//
//   uint32_t __thiscall ZIKLNKOBJ_vf005(ZIKLNKOBJ* this, ZStream* s);      // RET 4; AL = 1 on success, 0 when the header save fails; full EAX: see below
//
//   ra = 0x0047C0E0(this, s);  if (AL(ra) == 0) return ra;                  // __thiscall, 1 stack arg (RET 4); the whole EAX of the callee comes back
//   0x0042BDC0(s, *(u32*)(this+0x14F));  0x0042BE00(s, *(u8*)(this+0x136) /*zero-extended*/);  0x0042BDC0(s, *(u32*)(this+0x137));  (s, +0x105);  (s, +0x1ED);  (s, +0x128)
//                                                                           // stream writers: __thiscall on the stream, 1 stack arg (RET 4); 0x42BDC0 returns the stream pointer in EAX
//   0x0046FA00(this+0x153, s, this);  0x0046FA00(this+0x1A0, s, this);     // __thiscall, 2 stack args (RET 8): (stream, owner)
//   list = *(void**)(this+0x1F1);
//   if (list == 0 || list->vf5() == 0) { 0x0042BDC0(s, 0); return (r & ~0xFF) | 1; }       // r = that call's EAX: the stream pointer
//   n = (*(void**)(this+0x1F1))->vf5();  r = 0x0042BDC0(s, n);               // the count is fetched a SECOND time (the list pointer re-read); its result is written
//   list = *(void**)(this+0x1F1);  if (list == 0) return (r & ~0xFF) | 1;    // re-read after the write
//   uint32_t it[3];  list->vf18(it);  list = *(void**)(this+0x1F1);  e = list->vf20(it);       // +0x48 begin(it), +0x50 next(it) -> the entry object
//   while (it[0] != 0) {                                                     // the iterator word is tested BEFORE the entry is used (the first test is before the first entry)
//       0x0042BDC0(s, e->vf1());  e->vf5(s);                                 // +4 (id, no args), +0x14 (save, 1 arg: the stream)
//       list = *(void**)(this+0x1F1);  e = list->vf20(it);
//   }
//   return 1;                                                                 // `mov eax,[esp+0xC]` loaded the zero iterator word, then `mov al,1`
//
// EAX AT THE RET (R1): header fail -> the header callee's full EAX (its AL is 0; 0x0047C0E0 is not leaky: its fail path returns the EAX of 0x0043BBF0, a full writer); list empty / list gone
// -> the EAX of the LAST 0x0042BDC0 call (it ends in `mov eax,esi` = the stream pointer) with AL = 1 (`mov al,1` after it); loop done -> exactly 1. `mov al,1` keeps bits 8..31, so those are
// returned from the saved result, not recomputed. No entry-EAX dependency exists: 0x0047C0E0 and 0x0042BDC0 write EAX on every path (tools/audit_callee_eax.py: not leaky), and all virtual
// results here (+0x14, +0x48, +0x50, +4, +0x14 of the entry) are consumed or ignored.
// R2: the iterator buffer is 12 bytes (`sub esp,0xC`, `lea edx,[esp+0xC]` after three pushes = its start); the lab mocks write all of it.
// Unchecked (lab cannot see): the list vtable slots 5/18/20 and the entry slots 1/5 are called on whatever class the pointers hold (any class in the game); arities are those of the original's pushes.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf005(void* self, void* /*edx*/, void* s) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const uint32_t ra = h2::callThis<uint32_t>(0x0047C0E0, self, s);
    if ((ra & 0xFFu) == 0u) return ra;
    h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, 0x14F));
    h2::callThis<uint32_t>(0x0042BE00, s, static_cast<uint32_t>(rd<uint8_t>(self, 0x136)));
    h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, 0x137));
    h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, 0x105));
    h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, 0x1ED));
    h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, 0x128));
    h2::callThis<uint32_t>(0x0046FA00, me + 0x153, s, self);
    h2::callThis<uint32_t>(0x0046FA00, me + 0x1A0, s, self);
    void* list = rdp(self, 0x1F1);
    if (list == nullptr || h2::vcall<uint32_t>(list, 5) == 0u) {
        const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, s, 0u);
        return (r & 0xFFFFFF00u) | 1u;
    }
    list = rdp(self, 0x1F1);
    const uint32_t n = h2::vcall<uint32_t>(list, 5);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, s, n);
    list = rdp(self, 0x1F1);
    if (list == nullptr) return (r & 0xFFFFFF00u) | 1u;
    volatile uint32_t it[3];                                                 // written by the callees, read back below
    h2::vcall<uint32_t>(list, 18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)));
    list = rdp(self, 0x1F1);
    void* e = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(list, 20, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)))));
    while (it[0] != 0u) {
        h2::callThis<uint32_t>(0x0042BDC0, s, h2::vcall<uint32_t>(e, 1));
        h2::vcall<uint32_t>(e, 5, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)));
        list = rdp(self, 0x1F1);
        e = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(list, 20, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)))));
    }
    return 1u;
}

} // namespace h2::impl

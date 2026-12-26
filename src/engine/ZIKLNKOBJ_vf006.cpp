// ZIKLNKOBJ vtable slot 6 -- 0x00470310 -- load the object from a stream (the mirror of ZIKLNKOBJ_vf005): header via 0x0047C280, six fields, two sub-blocks, then rebuild the link list.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf006(ZIKLNKOBJ* this, ZStream* s);      // RET 4; AL = 1 on success, 0 when the header load fails; full EAX: see below
//
//   ra = 0x0047C280(this, s);  if (AL(ra) == 0) return ra;                  // __thiscall, 1 stack arg (RET 4); its whole EAX comes back
//   this->vf205();                                                          // +0x334, no args, result ignored
//   0x0042BDE0(s, this+0x14F);  0x0042BE20(s, this+0x136);  0x0042BDE0(s, this+0x137);  (s, +0x105);  (s, +0x1ED);  (s, +0x128)     // stream readers: __thiscall, 1 stack arg (the destination pointer)
//                                                                           // 0x42BE20 is the byte reader; the rest read a dword
//   0x0046FAA0(this+0x153, s, this);  0x0046FAA0(this+0x1A0, s, this);     // __thiscall, 2 stack args (RET 8)
//   n; 0x0042BDE0(s, &n);  if (n == 0) return 1;                            // n lives in the callee-owned argument slot [esp+0x1C]; EAX = the zero count, then `mov al,1`
//   p = 0x004DFA10(0x28);                                                   // __cdecl allocation (`add esp,4`), 1 arg
//   this->0x1F1 = (p ? 0x005AEDD0(p, 8, 0) /*__thiscall, 2 stack args, result stored: the object pointer*/ : 0);       // the STORED value is the constructor's EAX, not necessarily p
//   if (n != 0) do {                                                        // `test eax,eax ; jz` re-reads n from memory: it cannot be zero here (dead branch kept)
//       --n;  tmp; 0x0042BDE0(s, &tmp);                                     // the new n is stored BEFORE the read
//       e = this->vf241(tmp);                                               // +0x3C4, 1 stack arg; vtable read from `this` AFTER the stream read
//       e->vf6(s);                                                          // +0x18, 1 arg (the stream)
//       (*(void**)(this+0x1F1))->vf1(e);                                    // +4, 1 arg: add to the list; the list pointer is re-read from memory (a callee may set it)
//   } while (n != 0);
//   r = (*(void**)(this+0x1F1))->vf12(0);                                   // +0x30, 1 arg (0); ECX = the re-read list pointer
//   r = 0x004724A0(*(void**)(this+0x1F5), r);                               // __thiscall, 1 stack arg
//   return (r & 0xFFFFFF00) | 1;                                            // `mov al,1` keeps the upper bits of 0x004724A0's EAX
//
// EAX AT THE RET (R1): header fail -> the header callee's full EAX (AL = 0; 0x0047C280 not leaky); count 0 -> 1; otherwise (EAX of 0x004724A0 & ~0xFF) | 1. 0x004724A0 and the readers write EAX on every
// path (tools/audit_callee_eax.py: not leaky); the virtual results are consumed or ignored. The call to vf205 is made with EAX = the vtable pointer but its result is ignored.
// R2: `n` and `tmp` are single dwords in the original's frame (the callee-owned argument slot and the saved-ECX slot): the readers write 4 bytes each (`push 4` size), the mock writes exactly that.
// STRUCTURED EXCEPTION HANDLING NOT REPRODUCED (assumption the lab cannot check): the original registers an SEH frame (handler 0x0062DB2B, FS:[0] chain) around the allocation + constructor + loop whose
// only job is to free the 0x28-byte allocation if an exception propagates from the constructor / the load loop. The frame is removed again before every `ret`, so for any call that returns normally
// nothing differs; if an exception is raised inside those callees the original frees the block, this version leaks it (and FS:[0] does not point to this function's frame).
// Alloc-null path: the original stores 0 into this+0x1F1 and, if n != 0, calls vf241 and then dereferences the stored list pointer after it (a crash unless vf241 repaired the field); this does the same.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf006(void* self, void* /*edx*/, void* s) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const uint32_t ra = h2::callThis<uint32_t>(0x0047C280, self, s);
    if ((ra & 0xFFu) == 0u) return ra;
    h2::vcall<uint32_t>(self, 205);
    h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(me + 0x14F));
    h2::callThis<uint32_t>(0x0042BE20, s, static_cast<void*>(me + 0x136));
    h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(me + 0x137));
    h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(me + 0x105));
    h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(me + 0x1ED));
    h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(me + 0x128));
    h2::callThis<uint32_t>(0x0046FAA0, me + 0x153, s, self);
    h2::callThis<uint32_t>(0x0046FAA0, me + 0x1A0, s, self);
    volatile uint32_t n = 0;                                                  // written by the stream reader through its pointer
    h2::callThis<uint32_t>(0x0042BDE0, s, const_cast<uint32_t*>(&n));
    if (n == 0u) return 1u;
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x28u);
    uint32_t lst = 0u;
    if (p != 0u) lst = h2::callThis<uint32_t>(0x005AEDD0, reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 8u, 0u);
    wr<uint32_t>(self, 0x1F1, lst);
    if (n != 0u) {
        do {
            volatile uint32_t tmp = 0;
            n = n - 1u;
            h2::callThis<uint32_t>(0x0042BDE0, s, const_cast<uint32_t*>(&tmp));
            const uint32_t e = h2::vcall<uint32_t>(self, 241, tmp);
            void* const eo = reinterpret_cast<void*>(static_cast<uintptr_t>(e));
            h2::vcall<uint32_t>(eo, 6, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)));
            h2::vcall<uint32_t>(rdp(self, 0x1F1), 1, e);
        } while (n != 0u);
    }
    const uint32_t r12 = h2::vcall<uint32_t>(rdp(self, 0x1F1), 12, 0u);
    const uint32_t r = h2::callThis<uint32_t>(0x004724A0, rdp(self, 0x1F5), r12);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

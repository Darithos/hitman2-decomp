// FUN_00574a40 -- 0x00574A40 -- tracklnk_hm2_if.cpp: wrapper of a ZTRACKLNKHM2 (this+0x1C, vtable 0x00657910): sets a flag word on one sub-object, then releases every geom reference of a pointer array.
//   t = [this+0x1C];  o = t.vf9();  o.vf115(0x00100001);                // slot 9 = +0x24 (no arguments), slot 115 = +0x1CC (one stack argument, popped by the call)
//   t = [this+0x1C] (re-read);  for (p = [t+0x76E]; p != [t+0x772]; p += 4)  { v = [[p]+8]; if (v) 0x00424330([[g_pSysInterface]+0x98], v); }   // the end pointer is RE-READ after every round
//
//   uint32_t __thiscall FUN_00574a40(void* this, uint32_t unused);     // RET 4; the stack argument is never read
//   EAX AT THE RET: the end pointer [t+0x772] as last loaded (`mov eax,[esi+4]` with esi = t+0x76E, also on the first path before the first compare), written in full. The vf9 / vf115 results are not
//   returned. 0x00424330 = GeomRefToPtr (`mov ecx,[ecx+4] ; jmp 0x00428470`, RET 4: ONE argument), its result is ignored.
// Slot 9 of ZTRACKLNKHM2 (the stored vtable 0x00657910) takes no argument, slot 115's receiver (the object vf9 returns) is of an unidentified class; the single pushed argument is popped by the call
// itself (the original is balanced only then). Global g_pSysInterface 0x006A8C64 is read inside the loop, once per non-null reference. Verified in tests/lab/FUN_00574a40.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00574a40(void* self, void* /*edx*/, uint32_t /*unused*/) {
    void* const track = h2::rdp(self, 0x1C);
    void* const sub = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(track, 9)));   // call [eax+0x24]
    h2::vcall<uint32_t>(sub, 115, static_cast<uint32_t>(0x00100001));                                    // call [edx+0x1CC]
    void* const t = h2::rdp(self, 0x1C);                                                    // esi = [esi+0x1C] again
    uint32_t endp = h2::rd<uint32_t>(t, 0x772);                                             // mov eax,[esi+0x772]
    uint32_t cur = h2::rd<uint32_t>(t, 0x76E);                                              // mov edi,[esi+0x76E]
    if (cur != endp) {
        do {
            void* const rec = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(cur)), 0);      // mov eax,[edi]
            const uint32_t v = h2::rd<uint32_t>(rec, 8);                                    // mov eax,[eax+8]
            if (v != 0) {
                void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
                h2::callThis<uint32_t>(0x00424330, engine, v);
            }
            endp = h2::rd<uint32_t>(t, 0x772);                                              // mov eax,[esi+4] (esi = t+0x76E)
            cur += 4;
        } while (cur != endp);
    }
    return endp;
}

} // namespace h2::impl

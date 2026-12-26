// FUN_005f0b60 -- 0x005F0B60 -- sound.cpp: vtable slot 87 of the sound classes with vtables 0x00661420 and 0x00661810: walks a list of sound references and,
// for every one whose sample is loaded, fills the next play record of the buffer [this+0x48AB] and hands it to this->vf88.
//
//   uint32_t __thiscall FUN_005f0b60(void* this, List* list);   // RET 4
//
//   if (!list) return EAX unchanged (entryEax);
//   list->vf18(&it);  h = list->vf20(&it);                                 // it = 12-byte iterator on the stack (sub esp,0x10); both pop 1
//   while (it.first != 0) {
//       rec  = SRefToPtr([g_pSysInterface+0x98], h);                       // call [0x00664450] (.rdata, holds 0x004242C0 ZEngineDataBase::SRefToPtr, thiscall, RET 4)
//       out  = [this+0x48AB];
//       snd  = [g_pSysInterface+0x189C]->vf21(rec->[0x70]);                // g_pSysInterface reached through the .rdata pointer 0x006643D8 (= &g_pSysInterface)
//       smp  = [g_pSysInterface+0x189C]->vf110(snd);                       // re-read
//       if (!smp) this->vf113(snd);                                        // 0x005EF120, RET 4
//       else if (smp->[8]) {
//           if (rec->[4] == 5) { rec->[4] = 1; out->[8] = 1; } else out->[8] = 0;
//           out->[0x1C] = h; out->[0x14] = rec->[0xC4]; out->[0x20] = smp->[8]; out->[0x18] = (byte rec->[0x3C] >> 3) & 1;
//           out->[0x10] = (int)rec->[0x80] > 0 ? rec->[0x84] : -1; out->[0xC] = 0; if (byte rec->[0x3C] & 0x40) out->[0xC] = 1;
//           this->vf88(rec, out);                                          // 0x005EC240 (vtable 0x00661420), RET 8; purecall in 0x00661810
//           [this+0x48AB] += [[this+0x48AB]+4];
//       }
//       h = list->vf20(&it);
//   }
//   return 0;                                                              // EAX = it.first (0) at the loop exit and at the early exit after the first vf20
//
// EAX: the caller's EAX (entryEax) when list is null, else 0 (full EAX).
// Slots of this: from the stored vtables 0x00661420 (ctor store at 0x005EAF1E) and 0x00661810 (0x005ED7C0): slot = (offset)/4; slot 88 = 0x005EC240 (RET 8)
// or purecall, slot 113 = 0x005EF120 (RET 4) in both. Receivers of list slots 18 / 20 and of the 0x189C object's slots 21 / 110: unknown classes
// (`receiver unknown slot 18/20/21/110`), pops from the pushes (1 each).
// pad 0x005F0B9D (3 bytes `lea ecx,[ecx]`, executed once before the loop): not reproduced.
// Verified in the function lab (tests/lab/FUN_005f0b60.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f0b60(void* self, uint32_t entryEax, void* list) {
    if (!list) return entryEax;
    volatile uint32_t it[3];                                         // the original's 12-byte iterator at [esp+0xC]
    h2::vcall<uint32_t>(list, 18, (void*)it);
    uint32_t h = h2::vcall<uint32_t>(list, 20, (void*)it);
    while (it[0] != 0) {
        typedef uint32_t(__fastcall * SRefToPtrFn)(void*, void*, uint32_t);
        void* sys = h2::gp(h2::g<uint32_t>(0x006643D8));
        void* edb = h2::rdp(sys, 0x98);
        const SRefToPtrFn sref = (SRefToPtrFn)(uintptr_t)h2::g<uint32_t>(0x00664450);
        uint8_t* rec = (uint8_t*)(uintptr_t)sref(edb, nullptr, h);
        sys = h2::gp(h2::g<uint32_t>(0x006643D8));
        void* snd = h2::rdp(sys, 0x189C);
        uint8_t* out = (uint8_t*)h2::rdp(self, 0x48AB);
        const uint32_t sn = h2::vcall<uint32_t>(snd, 21, h2::rd<uint32_t>(rec, 0x70));
        sys = h2::gp(h2::g<uint32_t>(0x006643D8));
        snd = h2::rdp(sys, 0x189C);
        uint8_t* smp = (uint8_t*)(uintptr_t)h2::vcall<uint32_t>(snd, 110, sn);
        if (!smp) {
            h2::vcall<uint32_t>(self, 113, sn);
        } else if (h2::rd<uint32_t>(smp, 8) != 0) {
            if (h2::rd<uint32_t>(rec, 4) == 5) {
                h2::wr<uint32_t>(rec, 4, 1);
                h2::wr<uint32_t>(out, 8, 1);
            } else {
                h2::wr<uint32_t>(out, 8, 0);
            }
            h2::wr<uint32_t>(out, 0x1C, h);
            h2::wr<uint32_t>(out, 0x14, h2::rd<uint32_t>(rec, 0xC4));
            h2::wr<uint32_t>(out, 0x20, h2::rd<uint32_t>(smp, 8));
            h2::wr<uint32_t>(out, 0x18, (uint32_t)((h2::rd<uint8_t>(rec, 0x3C) >> 3) & 1));
            h2::wr<uint32_t>(out, 0x10, h2::rd<int32_t>(rec, 0x80) > 0 ? h2::rd<uint32_t>(rec, 0x84) : 0xFFFFFFFFu);
            h2::wr<uint32_t>(out, 0x0C, 0);
            if (h2::rd<uint8_t>(rec, 0x3C) & 0x40) h2::wr<uint32_t>(out, 0x0C, 1);
            h2::vcall<uint32_t>(self, 88, (void*)rec, (void*)out);
            uint8_t* e = (uint8_t*)h2::rdp(self, 0x48AB);
            h2::wr<uint32_t>(self, 0x48AB, (uint32_t)(uintptr_t)e + h2::rd<uint32_t>(e, 4));
        }
        h = h2::vcall<uint32_t>(list, 20, (void*)it);
    }
    return 0;
}

} // namespace h2::impl

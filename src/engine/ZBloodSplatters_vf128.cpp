// ZBloodSplatters vtable slot 128 -- 0x0044D3B0 -- for every splatter index i < this->0x20: ask the manager at g_pSysInterface->0x18A0->0x18 for an object, look it up and store it.
//
//   uint32_t __thiscall ZBloodSplatters_vf128(ZBloodSplatters* this);          // plain RET; EAX = the last value read from this->0x20 (the count), or 0 (see below)
//
// count = this->0x20;  if (count == 0) return 0;                                  // EAX = the loaded count = 0
// for (i = 0;;) {
//     sys = [0x006A8C64]; mgr = sys->0x18A0;                                      // g_pSysInterface (global POINTER, used unchecked; re-read in every step like the original)
//     s = mgr->0x18 .vf14(this->0x8->0x68, i);                                    // vtable +0x38, 2 stack args (first = [[this+8]+0x68], second = i)
//     if (s == 0) return s;                                                       // EAX = the call result = 0
//     r = ([0x006A8C64]->0x18A0->0x18).vf47(s, 0x0068355C /*address of a global*/);   // vtable +0xBC, 2 stack args
//     if (r != 0 && ([0x006A8C64]->0x18A0).vf31(r) != 0)                          // vtable +0x7C on the 0x18A0 object itself, 1 stack arg
//         this->0x54[i] = s;                                                      // dword array store
//     count = this->0x20; ++i; if (i == count) return count;                      // EAX = the re-read count
// }
// Callee-EAX: no call result reaches the return value except the zero test (s == 0 returns 0); the results of vf14 / vf47 / vf31 are tested and used as full registers. The static audit
// (tools/audit_callee_eax.py logic) finds none of the slot-14 / 47 / 31 targets of any class leaky (every path writes the full EAX), so plain virtual calls are exact.
// Global read: 0x006A8C64 (pointer, three reads per iteration, as in the original). Address-of: 0x0068355C is passed to vf47 (gaddr).
// Verified in the function lab (tests/lab/ZBloodSplatters_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBloodSplatters_vf128(void* self, void* /*edx*/) {
    uint32_t count = h2::rd<uint32_t>(self, 0x20);
    if (count == 0) return 0u;
    uint32_t i = 0;
    for (;;) {
        void* const mgr = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
        const uint32_t a = h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x68);
        void* const holder = h2::rdp(mgr, 0x18);
        const uint32_t s = h2::vcall<uint32_t>(holder, 14, a, i);
        if (s == 0) return s;
        void* const holder2 = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t r = h2::vcall<uint32_t>(holder2, 47, s, h2::gaddr(0x0068355C));
        if (r != 0) {
            void* const mgr3 = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
            const uint32_t r2 = h2::vcall<uint32_t>(mgr3, 31, r);
            if (r2 != 0) h2::wr<uint32_t>(h2::rdp(self, 0x54), i * 4u, s);
        }
        count = h2::rd<uint32_t>(self, 0x20);
        ++i;
        if (i == count) return count;
    }
}

} // namespace h2::impl

// ZBloodSplatters vtable slot 4 -- 0x0044C030 -- walk this object's entry arrays and ask the object at g_pSysInterface+0x170C to process each non-null entry; complain through
// the global assert handler when that fails.
//
//   uint32_t __thiscall ZBloodSplatters_vf004(ZBloodSplatters* this, uint32_t mode);       // RET 4; EAX = this->0x1C as last read (see below)
//
//   slot = ((uint8_t)mode != 0) ? 90 /*+0x168*/ : 89 /*+0x164*/;                           // only the LOW BYTE of the argument is tested (`mov al,[esp+4]; test al,al`)
//   for (i = 0; i < this->0x1C (re-read every iteration, unsigned compare; the first test is `jbe`: a count of 0 skips the loop); ++i) {
//       item = this->0x40[i];                                                              // dword array
//       if (item != 0) {
//           arg2 = this->0x4C[i];                                                          // second dword array (read only for non-null items)
//           mgr  = [[0x006A8C64] + 0x170C];                                                // g_pSysInterface (POINTER global), re-read each iteration
//           ok   = mgr.vf<slot>(item, arg2);                                               // 2 stack args (item is pushed LAST = first argument); only AL of the result is tested
//           if ((uint8_t)ok == 0) { h = [0x006A8C88]; if (h != 0) h(); else INT3; }        // global assert handler `void (*)()`, or a breakpoint
//       }
//   }
//   return this->0x1C;                                                                     // EAX = the last `mov eax,[esi+0x1C]` (0 when the loop was skipped)
//
// Callee-EAX: nothing from a callee reaches EAX (the count is reloaded after each iteration, before the loop test), so plain virtual calls are enough. The vcall's AL is the
// only bit used. The receiver is a pointer loaded from the sys-interface block, so the slot targets are unknown; only the AL contract matters.
// INT3: the original executes `INT3` when no handler is installed and then simply continues with the next entry; this does the same with __debugbreak().
// Not checkable by the lab: the register state the assert handler sees (the original calls it with whatever ECX/EDX the failed vcall left).
// Globals read: 0x006A8C64 (pointer, per item), 0x006A8C88 (function pointer, only on failure).
// Verified in the function lab (tests/lab/ZBloodSplatters_vf004.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBloodSplatters_vf004(void* self, void* /*edx*/, uint32_t mode) {
    const unsigned slot = ((mode & 0xFFu) != 0) ? 90u : 89u;
    uint32_t count = h2::rd<uint32_t>(self, 0x1C);
    if (count == 0) return count;
    uint32_t i = 0;
    do {
        const uint32_t item = h2::rd<uint32_t>(h2::rdp(self, 0x40), i * 4);
        if (item != 0) {
            const void* const arr2 = h2::rdp(self, 0x4C);
            void* const sys = h2::gp(0x006A8C64);
            const uint32_t arg2 = h2::rd<uint32_t>(arr2, i * 4);
            void* const mgr = h2::rdp(sys, 0x170C);
            const uint32_t ok = h2::vcall<uint32_t>(mgr, slot, item, arg2);
            if ((ok & 0xFFu) == 0) {
                const uint32_t h = h2::g<uint32_t>(0x006A8C88);
                if (h != 0) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
                else __debugbreak();
            }
        }
        count = h2::rd<uint32_t>(self, 0x1C);
        ++i;
    } while (i < count);
    return count;
}

} // namespace h2::impl

// ZItemTemplate vtable slot 176 -- 0x00473250 -- for every set bit of `mask` (bit i = slot i of the list at this+0x70, i = 0..6): store the geometry REFERENCE of `geom` into the list's i-th entry.
//
//   uint32_t __thiscall ZItemTemplate_vf176(ZItemTemplate* this, uint32_t geom, int32_t mask);     // RET 8; second parameter = entry EAX (see below)
//
// m = mask;  i = 0;  eax = <caller's EAX on entry>;
// loop (at most 7 rounds, i = 0..6):
//     if (m & 1) {
//         p = [this+0x70].vf1(i);                                // vtable +0x04, 1 stack arg (the index; RET 4); returns a pointer to the entry dword (kept in ESI)
//         eax = 0x00424310([g_pSysInterface]->0x98 /*ECX*/, geom);  // GeomPtrToRef, __thiscall, 1 stack arg; the global is read AFTER the vf1 call, [+0x98] before the call
//         *(uint32_t*)p = eax;
//     }
//     m >>= 1 (arithmetic: SAR, a negative mask never becomes zero);  if (m == 0) break;  i++;  if (i == 7) break;
// return eax;
//
// EAX AT THE RET: the result of the LAST 0x00424310 call (it stays in EAX across the following rounds and the exit), or -- when no bit among the visited rounds was set (e.g. mask == 0) --
// the CALLER's EAX on entry (never written on that path): hence the second parameter `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for it). Callee-EAX: 0x00424310 is
// `mov ecx,[ecx+4]; jmp 0x004283E0` (statically not a partial-EAX writer: tools/audit_callee_eax.py `leaky` is False; both of its paths write all of EAX); the slot-1 target of the list class (RET 4 in
// both classes that implement it) only has its result used as a pointer, so no preload is needed (checked statically, not by the lab).
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked, once per set bit). Verified in the function lab (tests/lab/ZItemTemplate_vf176.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf176(void* self, uint32_t entryEax, uint32_t geom, int32_t mask) {
    uint32_t eax = entryEax;
    int32_t m = mask;
    uint32_t i = 0u;
    for (;;) {
        if ((m & 1) != 0) {
            void* const p = h2::vcall<void*>(h2::rdp(self, 0x70), 1, i);
            const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
            eax = h2::callThis<uint32_t>(0x00424310, engine, geom);
            h2::wr<uint32_t>(p, 0, eax);
        }
        m >>= 1;
        if (m == 0) break;
        ++i;
        if (i == 7u) break;
    }
    return eax;
}

} // namespace h2::impl

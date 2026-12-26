// FUN_00491cf0 -- 0x00491CF0 (CCutSequenceList::GetSequence, called by CCutSequenceList_FrameUpdate) -- return the engine-resolved sequence geom of the N-th entry of the
// reference list behind this->0x6E->0x18 (walks the list with its RefRun iterator, counting entries).
//
//   uint32_t __thiscall FUN_00491cf0(void* this, uint32_t index);      // RET 4; EAX = 0, or the full EAX of 0x00424330 (GeomRefToPtr, all of EAX on every path)
//
// list = [[this+0x6E]+0x18]; if (!list) return 0;
// list->vf18(&run);                                 // RunInitNxtRef(RefRun*), RET 4
// r = [[this+0x6E]+0x18]->vf20(&run);               // RunNxtRef(RefRun*), RET 4 (0x005AE2D0: returns 0 or [ref]; all of EAX)
// if (run[0] == 0) return 0;                        // RefRun at the 12-byte local (the original's `sub esp,0xC`), word 0 = run pointer
// for (i = 0; ; r = [[this+0x6E]+0x18]->vf20(&run)) { if (i++ == index) return GeomRefToPtr([sys+0x98], r); if (run[0] == 0) return 0; }
//
// The receiver is the table at ZLIST+0x18: its vtables (0x0063B4B0 / 0x0065F098 / 0x0065F128 area, slot 18 = 0x005AF310, slot 20 = 0x005AE2D0) agree on RET 4 for both slots, and slot 20
// writes all of EAX on both paths, so plain calls are exact. The original re-reads [this+0x6E] and [+0x18] before every call after the first (kept). The loop's `lea ebx,[ebx]` filler
// at 0x00491D2A (6 bytes, in front of the loop head) is not reproduced: pad 00491D2A(6 bytes, skipped).
// Global: g_pSysInterface 0x006A8C64 read once, on the found path (unchecked pointer).
// Verified in the function lab (tests/lab/FUN_00491cf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00491cf0(void* self, void* /*edx*/, uint32_t index) {
    uint32_t run[3];                                  // RefRun: the original's 12-byte local
    const void* list = h2::rdp(h2::rdp(self, 0x6E), 0x18);
    if (list == nullptr) return 0u;
    h2::vcall<uint32_t>(list, 18, reinterpret_cast<uint32_t>(run));
    uint32_t r = h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x6E), 0x18), 20, reinterpret_cast<uint32_t>(run));
    if (run[0] == 0) return 0u;
    uint32_t i = 0;
    for (;;) {
        const uint32_t k = i++;
        if (k == index) {
            const void* const sys = h2::gp(0x006A8C64);
            return h2::callThis<uint32_t>(0x00424330, h2::rdp(sys, 0x98), r);
        }
        r = h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x6E), 0x18), 20, reinterpret_cast<uint32_t>(run));
        if (run[0] == 0) return 0u;
    }
}

} // namespace h2::impl

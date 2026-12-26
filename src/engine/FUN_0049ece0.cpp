// FUN_0049ece0 -- 0x0049ECE0 -- inventory.cpp: drain the reference list embedded at this+0x122: while the list is not empty, walk it and for the first entry whose geom answers true to its
// slot 115 with the flags 0x001007D2 (an "item that can be picked up" test), hand the entry to 0x0049E8E0 and remove the current reference (list slot 17), then start the walk again.
//
//   uint32_t __thiscall FUN_0049ece0(void* this);      // plain RET, no stack argument; EAX = 0 on every exit (the tested zero)
//
//   list = this + 0x122;                                               // the embedded list; its class is unknown (`receiver unknown slot 5 / 17 / 18 / 20`)
//   for (;;) {
//       if (list->vf5() == 0) return 0;                                // call [eax+0x14], no stack arg; only the zero test of EAX
//       list->vf18(&run);  ref = list->vf20(&run);                     // call [edx+0x48] / [edx+0x50], one stack arg each (run = the original's 12-byte local at [esp+0xC])
//       if (run[0] == 0) continue;
//       for (;;) {
//           geom = 0x00424330([g_pSysInterface+0x98], ref);            // GeomRefToPtr, thiscall, RET 4
//           if (geom != 0 && (AL of geom->vf115(0x001007D2)) != 0) {   // call [edx+0x1CC], one stack arg (ZGEOM family slot 115, RET 4)
//               0x0049E8E0(this, ref);  list->vf17(&run);  break;      // thiscall RET 4, then call [edx+0x44]
//           }
//           ref = list->vf20(&run);  if (run[0] == 0) return 0;
//       }
//   }
//
// The original has a 2-byte filler `mov edi,edi` in front of the loop head (0x0049ECEE): pad 0049ECEE(2 bytes, skipped). All visible results are tested zero / AL, so EAX is always the zero that left the loop and the
// callee-EAX rule does not apply. Verified in the function lab (tests/lab/FUN_0049ece0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049ece0(void* self, void* /*edx*/) {
    uint32_t run[3];
    const void* const list = static_cast<const uint8_t*>(self) + 0x122;
    for (;;) {
        if (h2::vcall<uint32_t>(list, 5) == 0u) return 0u;
        h2::vcall<uint32_t>(list, 18, reinterpret_cast<uint32_t>(run));
        uint32_t ref = h2::vcall<uint32_t>(list, 20, reinterpret_cast<uint32_t>(run));
        if (run[0] == 0) continue;
        for (;;) {
            const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
            if (g != 0) {
                if ((h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(g)), 115, 0x001007D2u) & 0xFFu) != 0u) {
                    h2::callThis<uint32_t>(0x0049E8E0, self, ref);
                    h2::vcall<uint32_t>(list, 17, reinterpret_cast<uint32_t>(run));
                    break;
                }
            }
            ref = h2::vcall<uint32_t>(list, 20, reinterpret_cast<uint32_t>(run));
            if (run[0] == 0) return 0u;
        }
    }
}

} // namespace h2::impl

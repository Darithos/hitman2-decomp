// CCutSequence_Init -- 0x0048FDB0 -- CCutSequence::Init(ZLIST*, DBREAD&) (vtable 0x0064C010 slot 32): run the sequence's LoadInit (own slot 33 = 0x0048FE80) on the reader, then walk the reference
// list behind this->0x6E->0x18 and hide every referenced geom whose name contains the text at 0x00688694 ("Position").
//
//   uint32_t __thiscall CCutSequence_Init(void* this, void* zlist /*unused*/, void* dbread);      // RET 8
//
//   r = this->vf33(dbread);                                            // call [eax+0x84], 1 stack arg (the DBREAD is the SECOND stack argument of Init)
//   list = [[this+0x6E]+0x18]; if (!list) return r;
//   list->vf18(&run);                                                  // RunInitNxtRef, RET 4 (run = the original's 12-byte local at [esp+4])
//   r = [[this+0x6E]+0x18]->vf20(&run);                                // RunNxtRef, RET 4 (0x005AE2D0: 0 or [ref], all of EAX)
//   while (run[0] != 0) {
//       g = 0x00424320([sys+0x98], r);                                 // __thiscall, 1 arg (RET 4): ref -> base geom
//       if (g && strstr(0x005BDED0(g), 0x00688694)) 0x005BC210(g, 1);  // 0x005A2650 is a cdecl 2-argument call (`add esp,8`); 0x005BDED0 plain RET (name), 0x005BC210 RET 4 (Hide)
//       r = [[this+0x6E]+0x18]->vf20(&run);                            // geom and list pointers re-read before every call
//   }
//   return r;                                                          // EAX = the last vf20 result (or vf33's when there is no list)
//
// Receivers: this is exactly CCutSequence here (the only vtable holding this function is 0x0064C010, whose slot 33 is 0x0048FE80 and writes all of EAX), the list is a LINKREFTAB-family table
// (slots 18 / 20 = 0x005AF310 / 0x005AE2D0 in all three of its vtables, RET 4 each, slot 20 writes all of EAX). PS2 twin (CCutSequence::Init, high): same structure.
// Global g_pSysInterface 0x006A8C64 is re-read in every loop pass, as the original does.
// Verified in the function lab (tests/lab/CCutSequence_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequence_Init(void* self, void* /*edx*/, void* /*zlist*/, void* dbread) {
    uint32_t run[3];                                                      // RefRun: 12 bytes of local, as `sub esp,0xC`
    uint32_t r = h2::vcall<uint32_t>(self, 33, reinterpret_cast<uint32_t>(dbread));
    const void* const list = h2::rdp(h2::rdp(self, 0x6E), 0x18);
    if (list == nullptr) return r;
    h2::vcall<uint32_t>(list, 18, reinterpret_cast<uint32_t>(run));
    r = h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x6E), 0x18), 20, reinterpret_cast<uint32_t>(run));
    while (run[0] != 0) {
        const void* const sys = h2::gp(0x006A8C64);
        const void* const geom = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424320, h2::rdp(sys, 0x98), r)));
        if (geom != nullptr) {
            const uint32_t name = h2::callThis<uint32_t>(0x005BDED0, geom);
            if (h2::callCdecl<uint32_t>(0x005A2650, name, 0x00688694u) != 0) h2::callThis<uint32_t>(0x005BC210, geom, 1u);
        }
        r = h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x6E), 0x18), 20, reinterpret_cast<uint32_t>(run));
    }
    return r;
}

} // namespace h2::impl

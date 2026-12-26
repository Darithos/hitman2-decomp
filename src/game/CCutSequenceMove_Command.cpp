// CCutSequenceMove_Command -- 0x00496FE0 -- CCutSequenceMove::Command(ushort id, void*) (cutsequence.cpp): when the command id matches this sequence (word this+0x72), take the root TM of the
// base geom (ref at this+0x120) and apply it (vtable slot 32 = 0x80, mat + pos) to every geom of the reference list embedded at this+0x74.
//
//   uint32_t __thiscall CCutSequenceMove_Command(void* this, uint32_t id, uint32_t unused);      // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
//   if ((uint16)id != word[this+0x72]) return 0;
//   g = 0x00424320([g_pSysInterface+0x98], [this+0x120]);  if (!g) return 0;        // GeomRefToBasePtr, RET 4
//   loc[15] (0x3C bytes, as `sub esp,0x3C`): run = loc[0..2] (RefRun), pos = loc[3..5], mat = loc[6..14] (36 bytes)
//   0x005BD0E0(g, mat, pos);                                                         // GetRootTM, RET 8
//   list = this + 0x74;  (a null `list` can only come from this == 0xFFFFFF8C: kept as in the original)
//   list->vf18(&run);                                                                // RunInitNxtRef, RET 4, result ignored
//   r = list->vf20(&run);                                                            // RunNxtRef, RET 4; slot 20 = 0x005AE2D0 in the LINKREFTAB family (all of EAX)
//   while (run[0] != 0) {
//       if (o = 0x00424330([g_pSysInterface+0x98] (re-read), r)) o->vf32(mat, pos);  // GeomRefToPtr RET 4; slot 32 (0x80): ZGEOM family 0x0043D160, RET 8 in every vtable
//       r = list->vf20(&run);
//   }
//   return 0;
//
// Receivers: list = the table embedded in this (LINKREFTAB family, slots 18 / 20 RET 4); the geom of slot 32 is a loaded pointer of any ZGEOM class (all pop 8). The original has a 7-byte
// `lea esp,[esp]` filler in front of the loop (0x00497049): pad 00497049(7 bytes, skipped). PS2 twin (CCutSequenceMove::Command, high): same loop.
// Verified in the function lab (tests/lab/CCutSequenceMove_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceMove_Command(void* self, void* /*edx*/, uint32_t id, uint32_t /*unused*/) {
    uint32_t loc[15];
    uint32_t* const run = &loc[0];
    const uint32_t pos = reinterpret_cast<uint32_t>(&loc[3]);
    const uint32_t mat = reinterpret_cast<uint32_t>(&loc[6]);
    if (static_cast<uint16_t>(id) != h2::rd<uint16_t>(self, 0x72)) return 0u;
    const uint32_t ref = h2::rd<uint32_t>(self, 0x120);
    const void* const geom = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424320, h2::rdp(h2::gp(0x006A8C64), 0x98), ref)));
    if (geom == nullptr) return 0u;
    h2::callThis<uint32_t>(0x005BD0E0, geom, mat, pos);
    const void* const list = reinterpret_cast<const uint8_t*>(self) + 0x74;
    if (list == nullptr) return 0u;
    h2::vcall<uint32_t>(list, 18, reinterpret_cast<uint32_t>(run));
    uint32_t r = h2::vcall<uint32_t>(list, 20, reinterpret_cast<uint32_t>(run));
    if (run[0] == 0) return 0u;
    for (;;) {
        const void* const obj = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), r)));
        if (obj != nullptr) h2::vcall<uint32_t>(obj, 32, mat, pos);
        r = h2::vcall<uint32_t>(list, 20, reinterpret_cast<uint32_t>(run));
        if (run[0] == 0) return 0u;
    }
}

} // namespace h2::impl

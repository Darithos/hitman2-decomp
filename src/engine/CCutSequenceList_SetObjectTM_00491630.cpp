// CCutSequenceList_SetObjectTM_00491630 -- 0x00491630 -- CCutSequenceList::SetObjectTM(uint param_1, uint param_2) (cutsequence.cpp; the overload that takes a geom reference): fetch the object's
// 3x3 matrix and position (the root TM of the base geom when this+0xAA is 0, else its own matrix / position transformed by the reference geom this+0xAA) and hand them on to the
// 3-argument SetObjectTM (0x004916F0).
//
//   uint32_t __thiscall CCutSequenceList_SetObjectTM_00491630(void* this, uint32_t a0, uint32_t a1);      // RET 8; EAX = the result of 0x004916F0 (all of EAX on every path)
//
//   g = 0x00424320([g_pSysInterface+0x98], a1);                    // GeomRefToBasePtr, thiscall, RET 4
//   loc[12] (0x30 bytes, as `sub esp,0x30`): pos = loc[0..2] (12 bytes), mat = loc[3..11] (36 bytes)
//   if ([this+0xAA] == 0)  0x005BD0E0(g, mat, pos);                // GetRootTM, RET 8
//   else { 0x005BCC90(g, mat);  0x005BCC70(g, pos);                // GetMat / GetPos, RET 4 each
//          g2 = 0x00424320([g_pSysInterface+0x98] (re-read), [this+0xAA] (re-read));  0x005BCED0(g2, mat, pos); }    // RET 8
//   return 0x004916F0(this, a0, mat, pos);                          // RET 0xC
//
// Callees (RET n read from their asm): 0x00424320 RET 4 (`mov ecx,[ecx+4] ; jmp ...`), 0x005BD0E0 RET 8, 0x005BCC90 RET 4, 0x005BCC70 RET 4, 0x005BCED0 RET 8, 0x004916F0 RET 0xC (it ends
// in a virtual call, 0x005BC970 or 0 and writes EAX on every path whatever EAX it is entered with, so no preload thunk). The matrix / position buffer has the original's 0x30 bytes (R2).
// PS2 twin (CCutSequenceList::SetObjectTM, high) has the same two branches. Global g_pSysInterface 0x006A8C64 read once per GeomRefToBasePtr call.
// Verified in the function lab (tests/lab/CCutSequenceList_SetObjectTM_00491630.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceList_SetObjectTM_00491630(void* self, void* /*edx*/, uint32_t a0, uint32_t a1) {
    uint32_t loc[12];                                                       // pos (12 bytes) below mat (36 bytes), the original's 0x30-byte local area
    const uint32_t pos = reinterpret_cast<uint32_t>(&loc[0]);
    const uint32_t mat = reinterpret_cast<uint32_t>(&loc[3]);
    const void* const geom = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424320, h2::rdp(h2::gp(0x006A8C64), 0x98), a1)));
    if (h2::rd<uint32_t>(self, 0xAA) == 0) {
        h2::callThis<uint32_t>(0x005BD0E0, geom, mat, pos);
    } else {
        h2::callThis<uint32_t>(0x005BCC90, geom, mat);
        h2::callThis<uint32_t>(0x005BCC70, geom, pos);
        const uint32_t ref = h2::rd<uint32_t>(self, 0xAA);
        const void* const geom2 = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424320, h2::rdp(h2::gp(0x006A8C64), 0x98), ref)));
        h2::callThis<uint32_t>(0x005BCED0, geom2, mat, pos);
    }
    return h2::callThis<uint32_t>(0x004916F0, self, a0, mat, pos);
}

} // namespace h2::impl

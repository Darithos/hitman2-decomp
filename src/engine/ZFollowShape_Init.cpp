// ZFollowShape_Init -- 0x0049BCE0 -- ZFollowShape::Init(ZLIST*, DBREAD&) (eventsbase.cpp; RET 8: the second stack argument is passed on to the base Init 0x0049BD90, the first is unused): copy the
// global time dword into this+0x76, ask the geom at this+0x6E for its transform (vf33: 3x3 matrix + position into the 0x30-byte local), put the geom into the engine's object group
// (group vf156) and apply the transform back (vf32), then latch the state from this+0x88.
//
//   uint32_t __thiscall ZFollowShape_Init(void* this, uint32_t unused, uint32_t dbread);      // RET 8; EAX = dword[this+0x88] (`mov eax,[esi+0x88]`, never changed afterwards)
//
//   0x0049BD90(this, dbread);                                                  // base Init, thiscall, RET 4
//   if (this+0x76 != g_pSysInterface+0x38) dword[this+0x76] = dword[g_pSysInterface+0x38];     // `cmp ecx,eax ; jz`: pointer compare, then a dword copy
//   loc[12] (0x30 bytes, `sub esp,0x30`): pos = loc[0..2] (12 bytes), mat = loc[3..11] (36 bytes)
//   geom = [this+0x6E];  geom->vf33(mat, pos);                                 // call [eax+0x84], 2 stack args (ZGEOM slot 33 = 0x0043D140, RET 8)
//   group = [[g_pSysInterface+0x98]+0xAD8];  group->vf156([[this+0x6E]+8], 0, 1);     // call [edx+0x270], 3 stack args
//   [this+0x6E]->vf32(mat, pos);                                               // call [edx+0x80], 2 stack args (ZGEOM slot 32 = 0x0043D160, RET 8)
//   v = dword[this+0x88];  dword[this+0x91] = 1;  dword[this+0x84] = v;  byte[this+0x90] = (v == 1) ? 0 : 1;   return v;
//
// Mixed-pop check (rule m, the site 0x0049BD37 slot 156 is in the prep's candidate list): the receiver is NOT this and not a ZWINPIC / ZLINEOBJ: it is the object at engine+0xAD8, a ZGROUP-family
// object (the same list FUN_0049afc0 walks with slot 21; ZGROUP_vf155's note: all 38 vtables that hold the slot-155 thunk point slot 156 at a RET 12 target, 0x0043FF30 in 36 classes), so the
// three pushes are popped by the call and nothing is left over: written with the usual per-call wrapper (`receiver family RET 12`). Slots 32 / 33 pop 2 in every ZGEOM vtable.
// All results are ignored except the final constant return, so the callee-EAX rule does not apply. The global is read twice (before the copy and before the group call), as in the original.
// Verified in the function lab (tests/lab/ZFollowShape_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZFollowShape_Init(void* self, void* /*edx*/, uint32_t /*unused*/, uint32_t dbread) {
    uint32_t loc[12];
    const uint32_t pos = reinterpret_cast<uint32_t>(&loc[0]);
    const uint32_t mat = reinterpret_cast<uint32_t>(&loc[3]);
    h2::callThis<uint32_t>(0x0049BD90, self, dbread);
    const void* const sys = h2::gp(0x006A8C64);
    const uintptr_t src = reinterpret_cast<uintptr_t>(sys) + 0x38;
    const uintptr_t dst = reinterpret_cast<uintptr_t>(self) + 0x76;
    if (dst != src) h2::wr<uint32_t>(self, 0x76, h2::rd<uint32_t>(sys, 0x38));
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 33, mat, pos);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const group = h2::rdp(engine, 0xAD8);
    const uint32_t child = h2::rd<uint32_t>(h2::rdp(self, 0x6E), 8);
    h2::vcall<uint32_t>(group, 156, child, 0u, 1u);
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 32, mat, pos);
    const uint32_t v = h2::rd<uint32_t>(self, 0x88);
    h2::wr<uint32_t>(self, 0x91, 1);
    h2::wr<uint32_t>(self, 0x84, v);
    h2::wr<uint8_t>(self, 0x90, (v == 1) ? 0 : 1);
    return v;
}

} // namespace h2::impl

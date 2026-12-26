// CLevelControl_MayNotSave -- 0x00507C30 -- levelcontrol.cpp: returns the (localised) reason string why the game may NOT be saved right now, or null when saving is allowed.
//
//   uint32_t __thiscall CLevelControl_MayNotSave(void* this);       // plain RET, no stack argument; EAX = 0x0068C95C ("not allowed" string) / 0x0068DFC8 / 0  -- a full write on every path
//
//   item = 0x00424330([[0x006A8C64]+0x98], [this+0x94]);                            // thiscall RET 4
//   if (byte[this+0x256])                         return 0x0068C95C;
//   if ((uint8_t) item->vf265())                  return 0x0068C95C;                // [[item]+0x424] (slot 265, stored vtable of the item's class; no stack argument)
//   if (!(uint8_t) 0x00512710(item))              return 0x0068C95C;                // thiscall plain RET, only AL is tested
//   if ((this+0x1D4)->vf5())                      return 0x0068C95C;                // [[this+0x1D4]+0x14] on the embedded member at this+0x1D4 (EAX tested in full)
//   com = 0x00422270([[0x006A8C64]+0x98]);  loc = 0;  com->vf34(0x00688920, &loc);   // [[com]+0x88], two stack arguments (pop 8): the engine object is RE-READ through the global
//   if (loc) return 0x0068C95C;
//   return ((int)[this+0x245] > 0) ? 0 : 0x0068DFC8;                                 // xor eax,eax ; setg al ; dec eax ; and eax,0x68DFC8
//
// C++: every path writes all of EAX, so no entryEax and no callee-EAX preload is needed (the virtual calls' results are only tested: AL of slot 265 and 0x00512710, all of EAX of slot 5, a local's value for
// slot 34). Receivers: slot 265 / slot 34: unknown classes (the item returned by 0x00424330, the COM object), slot 5: the member at this+0x1D4; pops inferred from the pushes (0 / 8 / 0). EDX is not live
// across any call. Verified in the function lab (tests/lab/CLevelControl_MayNotSave.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl_MayNotSave(void* self, void* /*edx*/) {
    void* const item = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(self, 0x94));
    if (h2::rd<uint8_t>(self, 0x256)) return 0x0068C95Cu;
    if (static_cast<uint8_t>(h2::vcall<uint32_t>(item, 265))) return 0x0068C95Cu;                // [[item]+0x424]
    if (!static_cast<uint8_t>(h2::callThis<uint32_t>(0x00512710, item))) return 0x0068C95Cu;
    if (h2::vcall<uint32_t>(static_cast<uint8_t*>(self) + 0x1D4, 5)) return 0x0068C95Cu;         // [[this+0x1D4]+0x14]
    void* const com = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t loc = 0;
    h2::vcall<uint32_t>(com, 34, 0x00688920u, &loc);                                              // [[com]+0x88]: (name, &out)
    if (loc) return 0x0068C95Cu;
    return (static_cast<int32_t>(h2::rd<uint32_t>(self, 0x245)) > 0) ? 0u : 0x0068DFC8u;
}

} // namespace h2::impl

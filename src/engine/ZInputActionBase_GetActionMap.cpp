// ZInputActionBase::GetActionMap -- 0x00409AE0 -- the action map this action base belongs to: walk up through the parent link [this+0xC].
//
//   ZActionMap* __thiscall ZInputActionBase_GetActionMap(ZInputActionBase* this);          // plain RET, no stack argument; EAX = (the map object + 0) or 0; returned as uint32_t
//
// p = this->parent;                                  // [this+0xC]
// if (p == 0) return 0;
// if (p->type /* [p+0] */ == 3) return p - 4;        // the parent IS a map entry: the map object sits 4 bytes below it (an embedded base, `add eax,-4`)
// if (p->type == 1) { q = p->owner /* [p+0xC] */; return q ? q - 4 : 0; }
// return 0;
// EAX is written in full on every path (`xor eax,eax` or the computed pointer), so there is no entry-EAX or partial-EAX case.
// Decided from the asm: __thiscall, no stack arguments (callers read: 0x0040ADB5, 0x0040B611, 0x004096A2, 0x0040BC91, 0x0040A8A4: `mov ecx,..; call 0x00409AE0`, nothing pushed for it, EAX used as a pointer).
// Verified in the function lab (tests/lab/ZInputActionBase_GetActionMap.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZInputActionBase_GetActionMap(void* self, void* /*edx*/) {
    const uint32_t parent = rd<uint32_t>(self, 0xC);
    if (parent == 0) return 0u;
    const uint32_t type = rd<uint32_t>(rdp(self, 0xC), 0);
    if (type == 3u) return parent - 4u;
    if (type != 1u) return 0u;
    const uint32_t owner = rd<uint32_t>(rdp(self, 0xC), 0xC);
    if (owner == 0) return 0u;
    return owner - 4u;
}

} // namespace h2::impl

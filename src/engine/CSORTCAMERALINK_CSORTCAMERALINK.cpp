// CSORTCAMERALINK_CSORTCAMERALINK -- 0x004C57A0 -- constructor of a camera sort link (cameracontrol.cpp): initialise the node and append it to the tail of the owner's list.
//
//   void* __thiscall CSORTCAMERALINK_CSORTCAMERALINK(void* this, void* owner, uint32_t key);   // RET 8; EAX = this (`mov eax,ecx` at the start, all of EAX)
//
//   this[0x14] (byte) = 0;  this[0x10] = owner;  this[0] = key;  this[4] = 0;
//   tail = owner[0x76];  this[8] = tail;  this[0xC] = 0;
//   if (tail) { tail[0xC] = this; owner[0x76] = this; }
//   else      { owner[0x72] = this; owner[0x76] = this; }                // empty list: head = tail = this
//   return this;
//
// Convention from the asm (`mov eax,ecx`, two stack arguments popped by `ret 8`) and the caller 0x004C5CA0 (`push camera ; push owner ; mov ecx,eax ; call`).
// Verified in the function lab (tests/lab/CSORTCAMERALINK_CSORTCAMERALINK.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

void* __fastcall CSORTCAMERALINK_CSORTCAMERALINK(void* self, void* /*edx*/, void* owner, uint32_t key) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint8_t>(self, 0x14, 0u);
    wr<uint32_t>(self, 0x10, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(owner)));
    wr<uint32_t>(self, 0, key);
    wr<uint32_t>(self, 4, 0u);
    const uint32_t tail = rd<uint32_t>(owner, 0x76);
    wr<uint32_t>(self, 8, tail);
    wr<uint32_t>(self, 0xC, 0u);
    if (tail != 0u) {
        wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(tail)), 0xC, me);
        wr<uint32_t>(owner, 0x76, me);
    } else {
        wr<uint32_t>(owner, 0x72, me);
        wr<uint32_t>(owner, 0x76, me);
    }
    return self;
}

} // namespace h2::impl

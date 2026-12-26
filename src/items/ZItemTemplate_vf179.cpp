// ZItemTemplate vtable slot 179 -- 0x00473030 -- ask obj for its "ItemState" sub-object, send it a message (0x20) with this->0x74, with the flag 0x800000 of obj->0x8's
// flags forced on around the message.
//
//   uint32_t __thiscall ZItemTemplate_vf179(ZItemTemplate* this, uint32_t a, ZObj* obj);      // RET 8
//
// state = obj->vf58(0x006872A4)            (virtual slot 58 = +0xE8; 0x006872A4 = the string "ItemState")
// sub   = obj->0x8;  keep = sub->0x3C & 0x800000          (sub and the flags are read once, after the vf58 call)
// 0x005BBFA0 (thiscall, ECX = sub) with (0x800000, 0)     (result ignored)
// if (state)  state->vf20(0x20, a, (uint16)this->0x74)    (virtual slot 20 = +0x50; the word is zero-extended and read after the 0x005BBFA0 call, the vtable after it too)
// return 0x005BBFA0 (thiscall, ECX = obj->0x8 re-read) with (keep, 0x800000)         <- EAX = the result of this last call
//
// The original ends with the 0x005BBFA0 call, so its result is the function's EAX.
// Verified in the function lab (tests/lab/ZItemTemplate_vf179.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplate_vf179(void* self, void* /*edx*/, uint32_t a, void* obj) {
    void* const state = h2::vcall<void*>(obj, 58, 0x006872A4u);
    void* const sub = rdp(obj, 0x8);
    const uint32_t keep = rd<uint32_t>(sub, 0x3C) & 0x00800000u;
    h2::callThis<uint32_t>(0x005BBFA0, sub, 0x00800000u, 0u);
    if (state != nullptr) {
        const uint32_t w = rd<uint16_t>(self, 0x74);
        h2::vcall<uint32_t>(state, 20, 0x20u, a, w);
    }
    return h2::callThis<uint32_t>(0x005BBFA0, rdp(obj, 0x8), keep, 0x00800000u);
}

} // namespace h2::impl

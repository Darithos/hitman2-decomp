// FUN_00489e80 -- 0x00489E80 -- lazily binds the pointer slot this+0x12C of an action-event object (action.cpp).
//
//   uint32_t __thiscall FUN_00489e80(void* this);            // plain RET, no stack argument
//
// if ([this+0x12C] != 0) return [this+0x12C];                // already bound: EAX = that value
// obj = [this+0x6E];                                         // a helper object
// obj->vf[0x118/4 = 70](word [0x006ABD3E], &this->0x12C, obj)  // 3 stack args pushed (edx = zero-extended word global, esi = this+0x12C, ecx = obj); result ignored
// if ([this+0x12C] == 0) { [this+0x12C] = this+0xA8; byte [this+0x88] = 1; }   // re-read after the call
// return [this+0x12C];                                       // EAX = the re-read value (the vcall result is overwritten)
// Slot 70: read from the receiver object's own vtable (loaded pointer, class unknown), arity 3 taken from the three pushes (the callee RET is not resolvable: any class).
// Global read: 0x006ABD3E (word). Verified in tests/lab/FUN_00489e80.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00489e80(void* self, void* /*edx*/) {
    uint32_t v = h2::rd<uint32_t>(self, 0x12C);
    if (v != 0) return v;
    void* const obj = h2::rdp(self, 0x6E);
    const uint32_t word = h2::g<uint16_t>(0x006ABD3E);
    const uint32_t slotAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x12Cu;
    h2::vcall<uint32_t>(obj, 70, word, slotAddr, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
    v = h2::rd<uint32_t>(self, 0x12C);
    if (v == 0) {
        v = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0xA8u;
        h2::wr<uint32_t>(self, 0x12C, v);
        h2::wr<uint8_t>(self, 0x88, 1);
    }
    return v;
}

} // namespace h2::impl

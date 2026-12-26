
// FUN_004c57e0 -- 0x004C57E0 -- constructor-like linker of cameracontrol.cpp: stores arg2 at this+0, this+0x14 = 1, this+0x10 = arg1 (a parent), and appends `this` to the parent's list:
// this+8 = parent->0x76 (old tail), this+0xC = 0, then if the old tail is non-null old_tail->0xC = this, else parent->0x72 = this (list head); parent->0x76 = this.
// Finally calls the helper 0x004C5780 (thiscall on this, one stack argument = arg3, RET 4) and returns this.
//
//   uint32_t __thiscall FUN_004c57e0(void* this, void* parent, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (mov eax,esi after the call; the callee's result is dropped)
//
// Convention from the asm: ECX is read before written (this), three stack arguments, RET 0xC. No direct caller was checked (vtable/constructor use).
// Calls: 0x004C5780 is __thiscall RET 4 (read from its asm); its result is overwritten by `mov eax,esi`, so a plain callThis is right.
// Verified in the function lab (tests/lab/FUN_004c57e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004c57e0(void* self, void* /*edx*/, void* parent, uint32_t a2, uint32_t a3) {
    h2::wr<uint32_t>(self, 0x00, a2);
    h2::wr<uint8_t>(self, 0x14, 1);
    h2::wr<uint32_t>(self, 0x10, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parent)));
    void* const tail = h2::rdp(parent, 0x76);
    h2::wr<uint32_t>(self, 0x08, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tail)));
    h2::wr<uint32_t>(self, 0x0C, 0);
    if (tail) {
        h2::wr<uint32_t>(tail, 0x0C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    } else {
        h2::wr<uint32_t>(parent, 0x72, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    }
    h2::wr<uint32_t>(parent, 0x76, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::callThis<uint32_t>(0x004C5780, self, a3);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

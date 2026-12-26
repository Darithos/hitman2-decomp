// ZTTFONT vtable slot 82 -- 0x004C3D70 -- run the base (ZWINOBJ) routine 0x004B9850, then call virtual slot 48 of this with the argument 1; EAX = that call's result.
//
//   uint32_t __thiscall ZTTFONT_vf082(ZTTFONT* this);     // plain RET; EAX = the result of the slot-48 call (last call before the RET)
//
// 1. callThis(0x004B9850, this)                   (ZWINOBJ_vf082, no stack args, plain RET; result ignored)
// 2. return this->vf48(1)                         (`mov eax,[esi]` AFTER step 1: the vtable pointer is re-read after the base call; `push 1 ; call [eax+0xC0]`, RET 4)
// EAX AT THE RET: the slot-48 target of ZTTFONT (and of its parents ZFONT / ZWINOBJ; ZTTFONT has no derived class) is 0x004B9640, which starts with `mov eax,[0x6A8C64]` (so the
// caller's EAX, here the vtable pointer, is dead) and ends with the result of 0x005BC210 (reached through 0x0043D200 / `mov eax,[esp+4]`), left in EAX by the bare `ret` of
// 0x0041CDA0. Every path writes EAX before it matters, so a plain call result is the original's EAX (no entryEax / thunk needed). The two 0x0041CDx0 `inc/dec` stubs
// are entered with EAX already loaded.
// Verified in the function lab (tests/lab/ZTTFONT_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTTFONT_vf082(void* self, void* /*edx*/) {
    h2::callThis<void>(0x004B9850, self);
    return h2::vcall<uint32_t>(self, 48, 1u);
}

} // namespace h2::impl

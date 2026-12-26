// ZWinGfxHandler vtable slot 82 -- 0x004BBFF0 -- run the base (ZWINGROUP) routine 0x004B9040, then call virtual slot 48 of this with the argument 1; EAX = that call's result.
//
//   uint32_t __thiscall ZWinGfxHandler_vf082(ZWinGfxHandler* this);     // plain RET; EAX = the result of the slot-48 call (last call before the RET)
//
// 1. callThis(0x004B9040, this)                   (ZWINGROUP_vf082, no stack args, plain RET; result ignored)
// 2. return this->vf48(1)                         (`mov eax,[esi]` AFTER step 1: the vtable pointer is re-read after the base call; `push 1 ; call [eax+0xC0]`, RET 4)
// EAX AT THE RET: slot 48 is 0x0043D200 in ZWinGfxHandler and in every class of its hierarchy (ZGEOM, ZGROUP, ZWINGROUP, CGfxHandlerHitman2): `mov eax,[esp+4] ; mov ecx,[ecx+8] ;
// mov [esp+4],eax ; jmp 0x005BC210`. EAX is loaded from the argument (the constant 1) before anything else, so the caller's EAX (the vtable pointer) is dead and the result is the
// one of 0x005BC210 whatever EAX was at the call: a plain call result is the original's EAX (no entryEax / thunk needed).
// Verified in the function lab (tests/lab/ZWinGfxHandler_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWinGfxHandler_vf082(void* self, void* /*edx*/) {
    h2::callThis<void>(0x004B9040, self);
    return h2::vcall<uint32_t>(self, 48, 1u);
}

} // namespace h2::impl

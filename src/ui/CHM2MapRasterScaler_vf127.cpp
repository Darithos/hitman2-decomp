// CHM2MapRasterScaler vtable slot 127 -- 0x0044BC80 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flags is set.
//
//   CHM2MapRasterScaler* __thiscall CHM2MapRasterScaler_vf127(CHM2MapRasterScaler* this, uint32_t flags);        // RET 4; EAX = this (the argument pointer, ALWAYS, also after the free)
//
// 0x00441B00(this)                       (__thiscall, no stack args: a `jmp 0x00455150` thunk that sets the vtable to 0x00646078 and tail-jumps to the base destructor body 0x0043BB50)
// if (flags & 1) 0x0043EE40(this)        (__cdecl, one stack arg, the caller pops it: the "operator delete" of the engine allocator)
// return this;
//
// Only bit 0 of the flags is tested (`test byte ptr [esp+8], 1`). The results of both callees are ignored: `mov eax, esi` overwrites EAX.
// Verified in the function lab (tests/lab/CHM2MapRasterScaler_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2MapRasterScaler_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00441B00, self);
    if (flags & 1u) h2::callCdecl<void>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

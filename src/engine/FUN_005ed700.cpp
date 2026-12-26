// FUN_005ed700 -- 0x005ED700 -- scalar deleting destructor (slot 1 of the class with vtable 0x006616D0): reset the vtable pointer and, when bit 0 of the flag argument is set, free
// the object. Returns this.
//
//   void* __thiscall FUN_005ed700(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   [this+0] = 0x006616D0;                              // written before the flag is looked at (the TEST comes first but only sets ZF)
//   if (flags & 1) 0x005F4400(this);                    // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// The flag test reads one byte ([esp+4], test 1): only bit 0 matters. Referenced only from the vtable (data ref 0x006616D4).
// Verified in the function lab (tests/lab/FUN_005ed700.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005ed700(void* self, void* /*edx*/, uint32_t flags) {
    h2::wr<uint32_t>(self, 0, 0x006616D0u);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl

// FUN_0040c9d0 -- 0x0040C9D0 -- scalar deleting destructor: run the destructor body 0x0040C9F0, then free the object when bit 0 of the flags argument is set; returns this.
//
//   void* __thiscall FUN_0040c9d0(void* this, uint32_t flags);        // RET 4 (a vtable slot-1 style entry: only a data reference at 0x0063B8D4); EAX = this ALWAYS (`mov eax,esi` before the ret)
//
//   0x0040C9F0(this);                                              // __thiscall, no stack arguments (RET), ECX = this
//   if (flags & 1) 0x004029D0(this);                         // `test byte ptr [esp+8],1`: bit 0 of the flags; __cdecl free function (RET, the caller does `add esp,4`) = a deallocation helper (forwards to a virtual call on the object held in [0x006A8C58])
//   return this;
//
// Only the low bit of the flags argument is tested (a byte test of its low byte). Both callees are mocked in the lab (their real code never runs there).
// 0x0040C9F0 (95 bytes: the derived destructor body, ends in a plain RET, reads ECX first) is a real function with its own frame; its result is dropped (EAX = this afterwards).
// Verified in the function lab (tests/lab/FUN_0040c9d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0040c9d0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0040C9F0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl

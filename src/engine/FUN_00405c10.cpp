// FUN_00405c10 -- 0x00405C10 -- scalar deleting destructor (vtable slot 0 of the class whose vtable is at 0x0063B698): run the body destructor, free this when flags bit 0 is set, return this.
//
//   void* __thiscall FUN_00405c10(void* this, uint32_t flags);      // RET 4; EAX = this
//
//   0x00403CF0(this) ;                      // __thiscall, no stack argument (the body destructor)
//   if (flags & 1) operator_delete(this);   // 0x004029D0: __cdecl, one stack argument (the caller pops: `add esp,4`)
//   return this;                            // `mov eax,esi` AFTER both calls: neither result reaches EAX, no callee-EAX question
// Verified in the function lab (tests/lab/FUN_00405c10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00405c10(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00403CF0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

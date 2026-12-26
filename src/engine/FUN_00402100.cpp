// FUN_00402100 -- 0x00402100 -- scalar deleting destructor (slot 0 of the class with vtable 0x0063B2C0 (data reference 0x0063B2C0)): run the destructor body 0x005B12D0 and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_00402100(void* this, uint32_t flags);   // RET 4; vtable-only (no direct caller), ECX read first; EAX = this (`mov eax,esi`, all of EAX, on both paths)
//
//   0x005B12D0(this);                                // the destructor body of the CSharedCom-like class (sets vtable 0x0063B2C0, SEH frame, tears down member objects): __thiscall, no stack argument, plain RET (its result is dead)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00402100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00402100(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005B12D0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl

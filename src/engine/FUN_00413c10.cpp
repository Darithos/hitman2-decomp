// FUN_00413c10 -- 0x00413C10 -- scalar-deleting destructor of the class whose vtable is at 0x0063BD78 (slot 5; 0x0063BD8C).
//
//   uint32_t __thiscall FUN_00413c10(void* this, uint32_t flags);     // RET 4; EAX = this
//
// FUN_00413c30(this);                          // the destructor body (__thiscall, RET 0, 449 bytes, with an SEH frame; not touched here)
// if (flags & 1) 0x004029D0(this);             // __cdecl free (ADD ESP,4 after the call); only the low byte's bit 0 is tested
// return this;                                 // MOV EAX,ESI: the results of both calls are dead
//
// Convention: ECX = this read first, one stack argument popped by RET 4 -> __thiscall. Found only through the vtable (no direct caller).
// Verified in the function lab (tests/lab/FUN_00413c10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413c10(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00413C30, self);
    if (flags & 1u) h2::callCdecl<void>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

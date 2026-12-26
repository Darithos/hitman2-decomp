// FUN_00413200 -- 0x00413200 -- scalar-deleting destructor of the class whose vtable is at 0x0063BD3C (slot 0).
//
//   uint32_t __thiscall FUN_00413200(void* this, uint32_t flags);     // RET 4; EAX = this
//
// FUN_00413220(this);                          // the destructor body (__thiscall, RET 0; sets the vtable and tail-jumps to 0x00410CD0)
// if (flags & 1) 0x004029D0(this);             // __cdecl free (one pushed argument, the original does ADD ESP,4); only the low byte's bit 0 is tested
// return this;                                 // MOV EAX,ESI: the results of both calls are dead, EAX is always this
//
// Convention: ECX = this read first (MOV ESI,ECX), one stack argument popped by RET 4 -> __thiscall. Found only through the vtable (no direct caller).
// 0x004029D0 reads no ECX (it loads ECX itself first), so it is called with callCdecl.
// Verified in the function lab (tests/lab/FUN_00413200.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413200(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00413220, self);
    if (flags & 1u) h2::callCdecl<void>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

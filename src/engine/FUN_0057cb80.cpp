// FUN_0057cb80 -- 0x0057CB80 -- scalar-deleting-destructor stub: run the base destructor body (0x00567410), free `this` when bit 0 of the argument is set, return this.
//
//   FUN_0057cb80* __thiscall FUN_0057cb80(FUN_0057cb80* this, uint32_t flags);        // RET 4; EAX = this on both paths
//
// callThis(0x00567410, this);                        // base destructor body (stores vtable 0x0065D648 into [this]), __thiscall, no stack args, result ignored
// if (flags & 1) delete(this);                       // 0x004029D0, __cdecl with one stack argument (the caller pops it); its result is ignored
// return this;
// Only bit 0 of the low byte is tested (`test byte [esp+8],1`). Referenced only from vtable data at 0x0065D8D0 (no direct caller).
// Verified in the function lab (tests/lab/FUN_0057cb80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0057cb80(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00567410, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

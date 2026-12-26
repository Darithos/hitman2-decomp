// FUN_005d5790 -- 0x005D5790 -- scalar deleting destructor (vtable slot at 0x00661108, SDL/script-engine class): reset the vtable pointer to 0x006610E0 and, when bit 0 of the flag
// argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_005d5790(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   [this] = 0x006610E0;                      // `mov dword ptr [esi],0x6610e0` (the destructor body is just this store)
//   if (flags & 1) 0x005F4400(this);          // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// No direct caller (vtable data reference only): ECX = this saved into ESI, one stack argument tested with `test byte ptr [esp+4],1` (the low byte: the same bit), `RET 4`.
// Verified in the function lab (tests/lab/FUN_005d5790.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005d5790(void* self, void* /*edx*/, uint32_t flags) {
    h2::wr<uint32_t>(self, 0, 0x006610E0u);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl

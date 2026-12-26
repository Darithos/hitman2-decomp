// FUN_00567be0 -- 0x00567BE0 -- gui_if.cpp (module guess): scalar deleting destructor of a class with an empty destructor body: store the base vtable 0x0065D648 and, when bit 0
// of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_00567be0(void* this, uint32_t flags);    // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   [this] = 0x0065D648;
//   if (flags & 1) 0x004029D0(this);          // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
// The flag test reads only the stack argument before the store (no observable order). Referenced as a table slot of 0x0065D570, 0x0065D5B8, 0x0065D600, 0x0065D648 (+1)
// (identical-code folded deleting destructors); no direct caller.
// Verified in the function lab (tests/lab/FUN_00567be0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00567be0(void* self, void* /*edx*/, uint32_t flags) {
    h2::wr<uint32_t>(self, 0, 0x0065D648u);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl

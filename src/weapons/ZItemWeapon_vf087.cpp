// ZItemWeapon vtable slot 87 -- 0x00476E80 -- a tail jump to 0x004747D0 with its own two stack arguments.
//
//   uint32_t __thiscall ZItemWeapon_vf087(ZItemWeapon* this, uint32_t a1, uint32_t a2);    // RET 8 (the callee's); EAX = the callee's result
//
// return callThis(0x004747D0, this, a1, a2);      // `mov edx,[esp+4]; mov [esp+4],edx; jmp 0x004747d0` (the store re-writes a1 with itself), ECX = this
// EDX = a1 at the jump but 0x004747D0 does not read EDX before writing it, and it writes EAX before reading it (mov eax,[esi+0x60]): entry EAX/EDX are no inputs.
// Verified in the function lab (tests/lab/ZItemWeapon_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf087(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    return h2::callThis<uint32_t>(0x004747D0, self, a1, a2);
}

} // namespace h2::impl

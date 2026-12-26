// ZItemTemplateWeapon vtable slot 111 (CopyProps) -- 0x00503E90 -- a bare tail jump to 0x00475360 (the item-template property copy).
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf111_CopyProps(ZItemTemplateWeapon* this, void* other);   // RET 4 (the callee's); EAX = the callee's result
//
// return callThis(0x00475360, this, other);   // `jmp 0x00475360`, ECX = this, one stack argument (callee RET 4)
// 0x00475360 does not read EAX before writing it (its first EAX action is `mov eax,[esi]` after a call), so the entry EAX is no input; its result is returned in full.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf111_CopyProps.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateWeapon_vf111_CopyProps(void* self, void* /*edx*/, uint32_t other) {
    return h2::callThis<uint32_t>(0x00475360, self, other);
}

} // namespace h2::impl

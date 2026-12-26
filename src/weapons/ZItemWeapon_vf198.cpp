// ZItemWeapon vtable slot 198 -- 0x00475530 -- get the weapon's owner object (vf201), then tail call 0x005BCCA0 on its sub-object at +8.
//
//   uint32_t __thiscall ZItemWeapon_vf198(ZItemWeapon* this, uint32_t a1, uint32_t a2);    // RET 8 (the callee's); EAX = the callee's result (= a2: the pointer it fills)
//
// o = this.vf201();                              // virtual slot 0x324/4 = 201, no stack args; used as a pointer (never null in practice: the original dereferences it)
// return callThis(0x005BCCA0, *(o + 8), a1, a2); // `mov ecx,[eax+8]; jmp 0x005bcca0`, the two stack arguments are the callee's (RET 8)
// 0x005BCCA0 ends with `mov eax,[esp+0xc]` (all of EAX); the vf201 target (0x00475540) writes EAX first, so no EAX preload is needed.
// Verified in the function lab (tests/lab/ZItemWeapon_vf198.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf198(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const void* const o = h2::vcall<const void*>(self, 201);
    return h2::callThis<uint32_t>(0x005BCCA0, rdp(o, 0x8), a1, a2);
}

} // namespace h2::impl

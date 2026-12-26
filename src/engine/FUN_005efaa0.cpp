// FUN_005efaa0 -- 0x005EFAA0 -- sound-engine object vtable slot 50 (vtables 0x00661420 / 0x00661810: 0x006614E8 / 0x006618D8; no direct caller): setter, `this->[0x49F4] = a`.
//
//   uint32_t __thiscall FUN_005efaa0(void* this, uint32_t a);        // RET 4; EAX = a (`mov eax,[esp+4]` ... `ret 4`, all of EAX)
//
// Convention decided from the asm (ECX used as the object, RET 4); the field sits at an unaligned offset (packed struct): memcpy accessor. Sibling of FUN_005efa90 (this+0x49F8).
// Verified in the function lab (tests/lab/FUN_005efaa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005efaa0(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 0x49F4, a);
    return a;
}

} // namespace h2::impl

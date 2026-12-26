// FUN_005c09f0 -- 0x005C09F0 -- store a dword at this+0 (the first field: a pointer / value) and return this.
//
//   void* __thiscall FUN_005c09f0(void* this, uint32_t v);        // RET 4; EAX = this (`mov eax,ecx`, all of EAX)
//
// Convention from the asm (ECX = this stored through, `RET 4`) and the callers (FUN_004278F0 0x004279EE, CallEvents 0x0043E1B4, ...: `push v ; call`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005c09f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005c09f0(void* self, void* /*edx*/, uint32_t v) {
    h2::wr<uint32_t>(self, 0, v);
    return self;
}

} // namespace h2::impl

// FUN_005b4670 -- 0x005B4670 -- forwarder: run 0x005B4400 on the sub-object at this+4 with the same stack argument (a direct tail jump).
//
//   uint32_t __thiscall FUN_005b4670(void* this, uint32_t arg);      // RET 4 (the target 0x005B4400 pops one stack argument, so this entry pops it too); vtable slot of the class block at 0x0065F3C8
//
//   jmp 0x005B4400 (ECX = this + 4, [esp+4] = arg)      // tail jump: EAX = the target's EAX
//
// 0x005B4400 (SEH frame, ends `call 0x005B28D0 ; ... ; ret 4`) writes EAX at its very first instructions (`mov eax,fs:[0]`), so the entry EAX never survives and no `entryEax` is needed.
// Its result is whatever the tail of that function leaves (returned as is). No direct caller (vtable data reference 0x0065F3D8): the argument count is the target's `RET 4`.
// Verified in the function lab (tests/lab/FUN_005b4670.cpp; the target is mocked at the jmp site). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b4670(void* self, void* /*edx*/, uint32_t arg) {
    return h2::callThis<uint32_t>(0x005B4400, static_cast<uint8_t*>(self) + 4, arg);
}

} // namespace h2::impl

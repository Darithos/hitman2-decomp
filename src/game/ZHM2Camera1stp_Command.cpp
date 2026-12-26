// ZHM2Camera1stp_Command -- 0x004EC270 -- (hm2camera1stp.cpp) forward the command (a1, a2) to the base handler 0x004C4B00 on the same object and answer 0.
//
//   uint32_t __thiscall ZHM2Camera1stp_Command(void* this, uint32_t a1, uint32_t a2);     // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   0x004C4B00(this, a1, a2);       // __thiscall, two stack arguments (RET 8), ECX = this untouched; `push [esp+8] ; push [esp+4]`: the first C argument is a1 (pushed last); result dead
//   return 0;
//
// Decided from the asm (ECX left as it came in for the callee, `ret 0x8`). Vtable-only function. PS2 twin: ZHM2Camera1stp::Command.
// Verified in the function lab (tests/lab/ZHM2Camera1stp_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2Camera1stp_Command(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x004C4B00, self, a1, a2);
    return 0u;
}

} // namespace h2::impl

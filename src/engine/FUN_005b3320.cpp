// FUN_005b3320 -- 0x005B3320 -- forwarder: run 0x005FCF90 on the sub-object pointer stored at this+4 (a direct tail jump).
//
//   uint32_t __thiscall FUN_005b3320(void* this);                    // plain RET, no stack argument (caller 0x00405D57 in Read: `mov ecx,esi ; call`, EAX unused there)
//
//   jmp 0x005FCF90 (ECX = [this+4])                     // tail jump: EAX = the target's EAX
//
// 0x005FCF90 is `mov eax,[ecx+0x112] ; ret` (writes all of EAX, plain RET, no stack argument), so the entry EAX never survives and no `entryEax` is needed; its result is returned.
// Verified in the function lab (tests/lab/FUN_005b3320.cpp; the target is mocked at the jmp site). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b3320(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005FCF90, h2::rdp(self, 4));
}

} // namespace h2::impl

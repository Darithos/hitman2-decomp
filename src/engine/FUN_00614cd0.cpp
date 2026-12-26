// FUN_00614cd0 -- 0x00614CD0 -- (ragdoll2.cpp) clear the dword at this + 0x3F + 4 * index (a table of dwords at this+0x3F).
//
//   uint32_t __thiscall FUN_00614cd0(void* this, uint32_t index);     // RET 4; EAX = index (`mov eax,[esp+4]` is the last write to EAX)
//
//   [this + 0x3F + index*4] = 0 ; return index ;
// No bounds check in the original; the dword is unaligned (+0x3F). Tail-jump target of ZBoneModifyBase_UnfixParticle (0x00613960).
// Verified in the function lab (tests/lab/FUN_00614cd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00614cd0(void* self, void* /*edx*/, uint32_t index) {
    h2::wr<uint32_t>(self, 0x3Fu + index * 4u, 0u);
    return index;
}

} // namespace h2::impl

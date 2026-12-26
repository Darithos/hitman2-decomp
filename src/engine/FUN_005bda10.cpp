// FUN_005bda10 -- 0x005BDA10 -- set the dword at this+0x50 (the parent / owner link) to `v`. Returns v.
//
//   uint32_t __thiscall FUN_005bda10(void* this, uint32_t v);        // RET 4; EAX = v (`mov eax,[esp+4]`, full EAX)
//
// Convention from the asm (ECX = this stored through, `RET 4`) and the callers (AttachGeom 0x0043FFC5, DetachGeom 0x004403DD: `push v ; call`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005bda10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bda10(void* self, void* /*edx*/, uint32_t v) {
    h2::wr<uint32_t>(self, 0x50, v);
    return v;
}

} // namespace h2::impl

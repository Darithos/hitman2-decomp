// ZT1GuideController_Command -- 0x0049B8B0 -- vtable method (data ref 0x0064CB84): answer a command whose id equals the word at this+0x72 by storing the dword at this+0x74 through the out pointer.
//
//   uint32_t __thiscall ZT1GuideController_Command(void* this, uint32_t cmd, void* out);   // RET 8; returns 0 in all of EAX (`xor eax,eax`)
//
//   id = (uint16_t)[this+0x72];
//   if (id != 0 && (uint16_t)cmd == id && out != 0) *(uint32_t*)out = [this+0x74];
//   return 0;
//
// R1: every path ends in `xor eax,eax ; ret 8`, so the result is a full 0 (uint32_t, not bool). The compare is a WORD compare (`cmp word ptr [esp+4],ax`): only the low 16 bits of `cmd` matter.
// Convention read from the asm (ECX = this, two stack arguments, RET 8); only a vtable reference exists.
// Verified in the function lab (tests/lab/ZT1GuideController_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZT1GuideController_Command(void* self, void* /*edx*/, uint32_t cmd, void* out) {
    const uint16_t id = h2::rd<uint16_t>(self, 0x72);
    if (id != 0 && static_cast<uint16_t>(cmd) == id && out != nullptr) {
        const uint32_t v = h2::rd<uint32_t>(self, 0x74);
        h2::wr<uint32_t>(out, 0, v);
    }
    return 0u;
}

} // namespace h2::impl

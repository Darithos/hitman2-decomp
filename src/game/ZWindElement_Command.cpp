// ZWindElement_Command -- 0x004B1370 -- vtable method (data ref 0x0064E894): on command 0x401 call 0x004B1910 on the object at this+0x76 with the dword at [this+0x6E]+8.
//
//   uint32_t __thiscall ZWindElement_Command(void* this, uint32_t cmd, void* data);   // RET 8 (data is never read); returns 0 in all of EAX (`xor eax,eax`)
//
//   if ((uint16_t)cmd == 0x401) 0x004B1910(ECX = [this+0x76], [ [this+0x6E] + 8 ]);   // __thiscall, one stack argument, RET 4; its result is overwritten
//   return 0;
//
// R1: both paths end in `xor eax,eax ; ret 8`: a full 0 (uint32_t, not bool). The compare is a WORD compare (`cmp word ptr [esp+4],0x401`). The read order is [this+0x6E], [obj+8], [this+0x76].
// Convention read from the asm (ECX = this, two stack arguments, RET 8); only a vtable reference exists. The callee's EAX never reaches ours, a plain callThis is correct.
// Verified in the function lab (tests/lab/ZWindElement_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWindElement_Command(void* self, void* /*edx*/, uint32_t cmd, void* /*data*/) {
    if (static_cast<uint16_t>(cmd) == 0x401u) {
        void* const owner = h2::rdp(self, 0x6E);
        const uint32_t arg = h2::rd<uint32_t>(owner, 8);
        void* const target = h2::rdp(self, 0x76);
        h2::callThis<uint32_t>(0x004B1910, target, arg);
    }
    return 0u;
}

} // namespace h2::impl

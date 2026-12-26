// ZAnimSequence::Command -- 0x004B2630 -- vtable slot 47 (vtable 0x0064E860): if the command id (low word of the first argument) equals the word at this+0x72, run 0x004B25D0.
//
//   uint32_t __thiscall ZAnimSequence_Command(ZAnimSequence* this, uint32_t id, uint32_t data);     // RET 8; EAX = 1 (all of EAX: `mov eax,1`); `data` is not used
//
//   if ((uint16_t)id == *(uint16_t*)(this+0x72)) 0x004B25D0(this);       // thiscall, no stack argument (RET 0), ECX = this; its result is discarded (EAX is overwritten by `mov eax,1`)
//   return 1;
// Conventions: only a vtable reference (no direct caller); ECX is read (`[ecx+0x72]`), RET 8 -> two stack arguments; 0x004B25D0 reads ECX first and ends in a plain RET.
// The 16-bit compare is `mov ax,[esp+4] ; cmp ax,[ecx+0x72]`: only the low words take part.
// Verified in the function lab (tests/lab/ZAnimSequence_Command.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAnimSequence_Command(void* self, void* /*edx*/, uint32_t id, uint32_t /*data*/) {
    if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x72)) {
        h2::callThis<uint32_t>(0x004B25D0, self);
    }
    return 1u;
}

} // namespace h2::impl

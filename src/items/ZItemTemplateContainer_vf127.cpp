// ZItemTemplateContainer vtable slot 127 -- 0x00478B50 -- scalar deleting destructor.
//
//   ZItemTemplateContainer* __thiscall ZItemTemplateContainer_vf127(ZItemTemplateContainer* this, uint8_t flags);      // RET 4
//
// Runs the destructor body 0x00478B70 (thiscall, no arguments); if bit 0 of the flag byte (the low byte of the stack argument) is set it then frees
// the object with the cdecl function 0x0043EE40(this). Returns EAX = this.
//
// Verified in the function lab (tests/lab/ZItemTemplateContainer_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateContainer_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00478B70, self);
    if ((flags & 1u) != 0) h2::callCdecl<void>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

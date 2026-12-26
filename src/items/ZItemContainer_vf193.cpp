// ZItemContainer vtable slot 193 -- 0x00479580 -- getter: the dword at +0x88 (the contained-items list sub-object pointer).
//
//   uint32_t __thiscall ZItemContainer_vf193(ZItemContainer* this);      // plain RET; RETURNS EAX = [this+0x88] (`mov eax,[ecx+0x88]`)
//
// Verified in the function lab (tests/lab/ZItemContainer_vf193.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemContainer_vf193(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x88);
}

} // namespace h2::impl

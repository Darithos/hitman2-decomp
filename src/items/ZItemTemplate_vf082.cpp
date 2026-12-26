// ZItemTemplate vtable slot 82 -- 0x00472CD0 -- call virtual slot 127 with 1 unless flag 0x400 is set on the object at this->+0x08.
//
//   uint32_t __thiscall ZItemTemplate_vf082(ZItemTemplate* this);            // RET; RETURNS what the original leaves in EAX (callers use it)
//
// owner = this->+0x08;  if (!(owner->+0x3C & 0x400)) return vcall(this, slot 127, 1);  return owner;
// EAX: flag clear = the vf127 result; flag set = the owner pointer (this->+0x08) still in EAX from the first load.
// Verified in the function lab (tests/lab/ZItemTemplate_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplate_vf082(void* self, void* /*edx*/) {
    void* const owner = rdp(self, 0x08);
    if (!(rd<uint32_t>(owner, 0x3C) & 0x400u)) return h2::vcall<uint32_t>(self, 127, 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(owner));
}

} // namespace h2::impl

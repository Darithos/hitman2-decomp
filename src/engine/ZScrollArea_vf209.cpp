// ZScrollArea::vf209 -- 0x004C2010 -- destroy the object at this+0xA8 (vf127(1)) and clear the field.
//
//   uint32_t __thiscall ZScrollArea_vf209(ZScrollArea* this);                                         // RET; RETURNS EAX (callers read it): see below
//
// o = this->0xA8;  if (o) { r = o.vf127(1);  this->0xA8 = 0;  return r; }  return <caller's EAX>;
// EAX AT THE RET: o != null: the result of the vf127 call (the following store does not touch EAX); o == null: the original never writes EAX on that path,
// so the caller's EAX comes back unchanged = `entryEax` (the hook stub copies it into EDX for functions whose 2nd parameter is named so).
// Verified in the function lab (tests/lab/ZScrollArea_vf209.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollArea_vf209(void* self, uint32_t entryEax) {
    void* const obj = rdp(self, 0xA8);
    if (obj == nullptr) return entryEax;
    const uint32_t r = h2::vcall<uint32_t>(obj, 127, 1u);
    wr<uint32_t>(self, 0xA8, 0);
    return r;
}

} // namespace h2::impl

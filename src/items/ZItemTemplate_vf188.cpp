// ZItemTemplate vtable slot 188 -- 0x00473150 -- look something up through virtual slot 144, falling back to this object.
//
//   void* __thiscall ZItemTemplate_vf188(ZItemTemplate* this);               // RET
//
// r = vcall(this, slot 144, (const char*)0x006872B8, 0);  return r ? r : this.
// Verified in the function lab (tests/lab/ZItemTemplate_vf188.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZItemTemplate_vf188(void* self, void* /*edx*/) {
    void* r = h2::vcall<void*>(self, 144, reinterpret_cast<const void*>(0x006872B8), 0u);
    return r ? r : self;
}

} // namespace h2::impl

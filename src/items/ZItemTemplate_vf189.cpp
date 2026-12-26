// ZItemTemplate vtable slot 189 -- 0x00473170 -- like ZItemTemplate_vf188 with the string constant 0x006872C4.
//
//   void* __thiscall ZItemTemplate_vf189(ZItemTemplate* this);               // RET
//
// r = vcall(this, slot 144, (const char*)0x006872C4, 0);  return r ? r : this.
// Verified in the function lab (tests/lab/ZItemTemplate_vf189.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZItemTemplate_vf189(void* self, void* /*edx*/) {
    void* r = h2::vcall<void*>(self, 144, reinterpret_cast<const void*>(0x006872C4), 0u);
    return r ? r : self;
}

} // namespace h2::impl

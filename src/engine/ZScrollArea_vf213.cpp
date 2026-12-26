// ZScrollArea::vf213 -- 0x004C2240 -- store an int as a float at this+0xB4, tell this about the object at this+0xA8 (vf210) when there is one, then vf211().
//
//   uint32_t __thiscall ZScrollArea_vf213(ZScrollArea* this, int32_t value);                  // RET 4; EAX = the result of the vf211() call (the last instruction before the RET is that call)
//
// this->0xB4 = (float)value;  o = this->0xA8;  if (o) this.vf210(o);  return this.vf211();
//
// (It was `void` until 2026-10-11: the original ends with MOV EAX,[ESI]; MOV ECX,ESI; CALL [EAX+0x34C]; POP ESI; RET 4, so the vf211 result is what the caller sees in EAX.
// The vf210 result is overwritten by the MOV EAX,[ESI] that follows and is not returned.)
// The vf211 of ZScrollArea (0x004C23E0) writes EAX on every path (0 when its +0xA4 object is null, otherwise the result of its last call), so a plain virtual call returns
// exactly what the original returns; the EAX at the call itself (the vtable pointer) is never observable.
// Verified in the function lab (tests/lab/ZScrollArea_vf213.cpp), full EAX compared. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollArea_vf213(void* self, void* /*edx*/, int32_t value) {
    void* const obj = rdp(self, 0xA8);
    wr<float>(self, 0xB4, static_cast<float>(value));
    if (obj != nullptr) h2::vcall<void>(self, 210, static_cast<const void*>(obj));
    return h2::vcall<uint32_t>(self, 211);
}

} // namespace h2::impl

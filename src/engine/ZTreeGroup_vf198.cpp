// ZTreeGroup::vf198 -- 0x00456F80 -- destroy the child object held in the (unaligned) dword field at this+0x71 and clear the field.
//
//   uint32_t __thiscall ZTreeGroup_vf198(ZTreeGroup* this);                       // RET; returns the EAX the original leaves (callers may use it)
//
// o = this->(+0x71);  if (o) { 0x005C7860(o)  (__thiscall, no stack args: the destructor body);
//                              r = 0x004029D0(o)  (__cdecl, one stack arg, the caller pops it: the engine's free);
//                              this->(+0x71) = 0;  return r; }
// return entryEax;
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   field non-null: EAX is the FULL result of the 0x004029D0 call (the last thing that writes EAX; the result of 0x005C7860 is overwritten);
//   field null: no instruction writes EAX, so the CALLER's EAX at entry comes back unchanged (entryEax).
// Verified in the function lab (tests/lab/ZTreeGroup_vf198.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf198(void* self, uint32_t entryEax) {
    void* const obj = rdp(self, 0x71);
    if (obj == nullptr) return entryEax;
    h2::callThis<uint32_t>(0x005C7860, obj);
    const uint32_t r = h2::callCdecl<uint32_t>(0x004029D0, obj);
    wr<uint32_t>(self, 0x71, 0);
    return r;
}

} // namespace h2::impl

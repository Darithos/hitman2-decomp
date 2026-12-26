// ZParticleTemplate vtable slot 83 -- 0x00446690 -- run the ZGEOM base step, then 0x004466B0(&slot, this + 0xE8) with a one-dword local that holds `this`.
//
//   uint32_t __thiscall ZParticleTemplate_vf083(ZParticleTemplate* this);        // plain RET, no stack args; EAX = the result of the 0x004466B0 call (last call before the RET)
//
// 1. callThis(0x0043E670, this)                            (ZGEOM_vf083, __thiscall, no stack args; result ignored: overwritten by `lea eax,[esi+0xE8]`)
// 2. uint32_t slot = this;                                 (the original reserves it with `push ecx`, i.e. it holds the entry ECX = this; 4 bytes, the only room it has)
// 3. return callThis(0x004466B0, this, &slot, this + 0xE8) (__thiscall, 2 stack args, RET 8: the callee stores a game pointer through arg 1 (into `slot`, nothing reads it afterwards) and
//                                                           writes this->0xE8 back through arg 2. Its last write before the RET is `mov eax,[edx+0x14]`, so it always returns a
//                                                           full EAX; the caller leaves it in EAX.)
// Verified in the function lab (tests/lab/ZParticleTemplate_vf083.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleTemplate_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0043E670, self);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    return h2::callThis<uint32_t>(0x004466B0, self, &slot, static_cast<uint8_t*>(self) + 0xE8);
}

} // namespace h2::impl

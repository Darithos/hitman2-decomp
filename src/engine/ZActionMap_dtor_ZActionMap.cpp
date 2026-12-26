// ZActionMap_dtor_ZActionMap -- 0x00409C70 -- ZActionMap destructor body (no scalar-deleting wrapper).
//
//   uint32_t __thiscall ZActionMap_dtor_ZActionMap(void* this);         // plain RET, no stack argument; EAX = [this+0x15] (the owner pointer, loaded last)
//
//   p = [this+0xC] ; [this] = 0x0063B804 (the class vtable) ;
//   if (p) 0x004029D0(p) ;                          // __cdecl (caller `add esp,4`), one argument
//   0x0040A220(this) ;                              // __thiscall, no stack argument (the base-class teardown)
//   o = [this+0x1D] ; if (o) o->vf0(1) ;            // `call [eax]` with push 1: the scalar deleting destructor slot of that object (slot 0 of o's own vtable)
//   owner = [this+0x15] ; if ([owner+0x133C] == this) [owner+0x133C] = 0 ;   // the owner object is dereferenced unchecked
//   return owner ;                                   // EAX = the value loaded by `mov eax,[esi+0x15]`; no call result reaches EAX at the RET
//
// Verified in the function lab (tests/lab/ZActionMap_dtor_ZActionMap.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActionMap_dtor_ZActionMap(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0xC);
    h2::wr<uint32_t>(self, 0, 0x0063B804u);
    if (p) h2::callCdecl<uint32_t>(0x004029D0, p);
    h2::callThis<uint32_t>(0x0040A220, self);
    void* const o = h2::rdp(self, 0x1D);
    if (o) h2::vcall<uint32_t>(o, 0, 1u);
    void* const owner = h2::rdp(self, 0x15);
    if (h2::rd<uint32_t>(owner, 0x133C) == (uint32_t)(uintptr_t)self) h2::wr<uint32_t>(owner, 0x133C, 0u);
    return (uint32_t)(uintptr_t)owner;
}

} // namespace h2::impl

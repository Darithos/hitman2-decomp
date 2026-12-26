// FUN_005de7d0 -- 0x005DE7D0 -- OpaqueType_t base constructor: store the base vtable 0x0065D648, then ask the first argument (an object) to fill the embedded member at this+4 (called by ~12
// derived constructors: 0x0058A2E9, 0x00567449, ...).
//
//   OpaqueType_t* __thiscall FUN_005de7d0(OpaqueType_t* this, Registry* reg, uint32_t unused);   // RET 8 (two stack arguments; only the first is read); EAX = this
//
//   this->vtable = 0x0065D648 ;
//   reg->vf023(this + 4) ;                        // [eax+0x5C] of reg's vtable, read AFTER the store above (reg == this would see the new vtable), one stack argument (the callee pops it: RET 4)
//   return this ;                                 // `mov eax,esi`
//
// EAX = this on the only path (full write): the callee's result is ignored. vtable slot 23 pops one argument: the function ends in `ret 8` with nothing else pushed and the
// pushed `edx` is never removed by us (RET 4 of the callee). The aliasing case reg == this cannot be driven in the lab (the vtable 0x0065D648 has 9 slots; slot 23 would read past it).
// Verified in the function lab (tests/lab/FUN_005de7d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005de7d0(void* self, void* /*edx*/, void* reg, uint32_t /*unused*/) {
    const uint32_t member = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 4u;
    h2::wr<uint32_t>(self, 0, 0x0065D648u);
    h2::vcall<uint32_t>(reg, 23, member);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

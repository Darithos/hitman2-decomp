// FUN_00413190 -- 0x00413190 -- constructor of a force-feedback effect object (vtable 0x0063BD3C): run the base constructor 0x00410C70(2), then set the float defaults.
//
//   uint32_t __thiscall FUN_00413190(void* this);                 // plain RET, no stack argument; EAX = this
//
//   0x00410C70(this, 2) ;                                         // __thiscall, one stack argument, RET 4, result not used (EAX is overwritten by `mov eax,0x3f800000`)
//   [this+0xA3] = [this+0x8F] = [this+0x93] = [this+0x97] = [this+0x9B] = [this+0x9F] = 1.0f (0x3F800000) ;
//   [this] = 0x0063BD3C ;                                         // vtable, stored after the base constructor
//   [this+0x83] = 10.0f (0x41200000) ; [this+0x87] = 30.0f (0x41F00000) ; [this+0x8B] = 5.0f (0x40A00000) ;
//   return this ;
//
// Verified in the function lab (tests/lab/FUN_00413190.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413190(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00410C70, self, 2u);
    h2::wr<uint32_t>(self, 0xA3, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x8F, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x93, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x97, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x9B, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x9F, 0x3F800000u);
    h2::wr<uint32_t>(self, 0, 0x0063BD3Cu);
    h2::wr<uint32_t>(self, 0x83, 0x41200000u);
    h2::wr<uint32_t>(self, 0x87, 0x41F00000u);
    h2::wr<uint32_t>(self, 0x8B, 0x40A00000u);
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl

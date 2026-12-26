// FUN_0040d8a0 -- 0x0040D8A0 -- constructor-like initialiser: vtable 0x0063B920, fields +4 and +8 = 0; returns `this`.
//
//   void* __thiscall FUN_0040d8a0(void* this);          // RET (no stack arguments); called from FUN_0040eaf0 (0x0040EB0F); EAX = this
//
//   this->0x00 = 0x0063B920;  this->0x04 = 0;  this->0x08 = 0;
//   return this;                                         // `mov eax,ecx` at the top, never overwritten: callers read it
//
// Verified in the function lab (tests/lab/FUN_0040d8a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0040d8a0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x0063B920u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    return self;
}

} // namespace h2::impl

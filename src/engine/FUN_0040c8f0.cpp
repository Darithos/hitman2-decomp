// FUN_0040c8f0 -- 0x0040C8F0 -- constructor-like initialiser: vtable 0x0063B888, field +8 = 1234, field +0xC = 0, byte +0x11 = 0; returns `this`.
//
//   void* __thiscall FUN_0040c8f0(void* this);          // RET (no stack arguments); called from FUN_0040c980 (0x0040C983); EAX = this
//
//   this->0x00 = 0x0063B888;  this->0x08 = 0x4D2;  this->0x0C = 0;  *(uint8_t*)(this + 0x11) = 0;       // stores in this order
//   return this;                                         // `mov eax,ecx` at the top, never overwritten: callers read it
//
// Verified in the function lab (tests/lab/FUN_0040c8f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0040c8f0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x0063B888u);
    h2::wr<uint32_t>(self, 0x08, 0x4D2u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint8_t>(self, 0x11, 0u);
    return self;
}

} // namespace h2::impl

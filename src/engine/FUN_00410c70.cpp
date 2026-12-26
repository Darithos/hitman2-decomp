// FUN_00410c70 -- 0x00410C70 -- constructor of the 13-slot class with vtable 0x0063BBC8: stores the argument, the vtable, clears the pointer and two flag bytes, and points a
// self reference at itself.
//
//   void* __thiscall FUN_00410c70(void* this, uint32_t a1);   // RET 4; EAX = this (`mov eax,ecx`)
//
//   this[0x04] = a1;  this[0x00] = 0x0063BBC8;  this[0x08] = 0;  *(u8*)(this + 0x10) = 0;  *(u8*)(this + 0x11) = 0;  this[0x0C] = this;     // in the original's order
//
// Callers (FUN_00413190 etc.) run `push 2 ; mov esi,ecx ; call 0x00410C70`: ECX = this, one stack argument popped by the callee. EAX = this at the RET (all of EAX).
// Verified in the function lab (tests/lab/FUN_00410c70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00410c70(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0x04, a1);
    h2::wr<uint32_t>(self, 0x00, 0x0063BBC8u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint8_t>(self, 0x10, 0);
    h2::wr<uint8_t>(self, 0x11, 0);
    h2::wr<uint32_t>(self, 0x0C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    return self;
}

} // namespace h2::impl

// FUN_005f9780 -- 0x005F9780 -- base-class constructor body of the sound classes (vtable 0x0066219C): set the vtable pointer, clear this[1]; returns this.
//
//   void* __thiscall FUN_005f9780(void* this);       // plain RET, no stack argument (caller 0x005F97D0: `call` with ECX = this); EAX = this (`mov eax,ecx`, all of EAX)
//
//   this[0] = 0x0066219C;  this[1] = 0;  return this;
//
// Verified in the function lab (tests/lab/FUN_005f9780.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005f9780(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x0066219Cu);
    h2::wr<uint32_t>(self, 4, 0u);
    return self;
}

} // namespace h2::impl

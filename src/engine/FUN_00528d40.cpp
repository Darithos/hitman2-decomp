// FUN_00528d40 -- 0x00528D40 -- constructor of a derived control helper class (vtable 0x0065966C; sole caller 0x0051FBD9 in FUN_0051FB60): run the base constructor 0x00528820 with the owner argument, then set the own vtable and clear a byte flag.
//
//   void* __thiscall FUN_00528d40(void* this, uint32_t owner);     // RET 4; EAX = this (`mov edx,ecx` ... `mov eax,edx`: all of EAX)
//
//   0x00528820(this, owner);                   // base constructor: __thiscall, one stack argument, RET 4 (FUN_00528820); its result is dead
//   this->[0] = 0x0065966C;                // vtable
//   this->[0x18] (byte) = 0;
//   return this;
//
// The original keeps `this` in EDX across the base-constructor call (`mov edx,ecx ; call ; mov [edx],vtable`), relying on 0x00528820 not touching EDX; this reimplementation holds it in a local, so it does
// not depend on EDX. (A hook of 0x00528820 must preserve EDX while the original of this function still runs.)
// Verified in the function lab (tests/lab/FUN_00528d40.cpp): the base constructor is mocked by a NAKED mock that preserves EDX like the real one. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00528d40(void* self, void* /*edx*/, uint32_t owner) {
    h2::callThis<uint32_t>(0x00528820, self, owner);
    h2::wr<uint32_t>(self, 0, 0x0065966Cu);
    h2::wr<uint8_t>(self, 0x18, 0u);
    return self;
}

} // namespace h2::impl

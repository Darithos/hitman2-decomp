// FUN_005b2900 -- 0x005B2900 -- constructor of a small inline string object (a char* pointing at its own inline buffer): this->[0] = this+4, empty string at this+4. Called with ECX = a
// stack/embedded object by CalcTotalName, FUN_00402350, FUN_00416540 ...
//
//   void* __thiscall FUN_005b2900(void* this);     // plain RET, no stack argument; EAX = this (`mov eax,ecx` first, never changed: all of EAX)
//
//   this->[0] = this + 4 ;  *(uint8_t*)(this + 4) = 0 ;  return this;       // in this order
//
// Verified in the function lab (tests/lab/FUN_005b2900.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005b2900(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 4u);
    h2::wr<uint8_t>(self, 4, 0u);
    return self;
}

} // namespace h2::impl

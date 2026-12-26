// FUN_005528e0 -- 0x005528E0 -- constructor-like initialiser of a saveinv.cpp stream object: reset it with 0x005529D0 and return it. Callers: FUN_005556E0 (0x005556F2), FUN_00555620
// (0x00555656) and 0x005529F5, all with ECX = the object.
//
//   void* __thiscall FUN_005528e0(void* this);     // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005529D0(this);                              // __thiscall, no stack argument, plain RET (`mov [ecx],0 ; mov [ecx+4],0 ; ret`); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005528e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005528e0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005529D0, self);
    return self;
}

} // namespace h2::impl

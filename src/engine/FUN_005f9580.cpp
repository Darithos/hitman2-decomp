// FUN_005f9580 -- 0x005F9580 -- constructor of the 0x7FF-entry handle pool at this+0x852 of the sound object (caller 0x005ED765): runs the initialiser 0x005F9590 and returns this.
//
//   void* __thiscall FUN_005f9580(void* this);       // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005F9590(this);                  // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005f9580.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f9580(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005F9590, self);
    return self;
}

} // namespace h2::impl

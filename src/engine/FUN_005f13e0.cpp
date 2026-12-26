// FUN_005f13e0 -- 0x005F13E0 -- constructor of the sound-engine class with vtable 0x00661B58: run the base constructor 0x005ECB70, install the class's vtable and clear a field. Returns this.
//
//   void* __thiscall FUN_005f13e0(void* this);        // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005ECB70(this);                                 // __thiscall, no stack argument, plain RET (its result, = this, is not used: ESI keeps this); the base constructor installs its own vtable
//   [this]        = 0x00661B58;                       // `mov dword ptr [esi],0x661b58`
//   [this+0xA274] = 0;                                // `mov dword ptr [esi+0xa274],0`
//   return this;
//
// Callers (direct): FUN_005eb2d0 and FUN_005eb830 (`mov ecx,eax ; call 0x005F13E0` on a fresh allocation): __thiscall, no stack argument.
// Verified in the function lab (tests/lab/FUN_005f13e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f13e0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005ECB70, self);
    h2::wr<uint32_t>(self, 0, 0x00661B58u);
    h2::wr<uint32_t>(self, 0xA274, 0u);
    return self;
}

} // namespace h2::impl

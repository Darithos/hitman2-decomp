// FUN_005f23d0 -- 0x005F23D0 -- constructor of the class with vtable 0x00661CD8: base constructor 0x005ECB70, then set the vtable; returns this.
// Called by FUN_005eb2d0 (0x005EB4E1) and FUN_005eb830 (0x005EB940).
//
//   void* __thiscall FUN_005f23d0(void* this);      // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005ECB70(this);                    // __thiscall, no stack argument, plain RET; its result is not used (EAX is overwritten below)
//   [this] = 0x00661CD8 ; return this ;
// Verified in the function lab (tests/lab/FUN_005f23d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f23d0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005ECB70, self);
    h2::wr<uint32_t>(self, 0, 0x00661CD8u);
    return self;
}

} // namespace h2::impl

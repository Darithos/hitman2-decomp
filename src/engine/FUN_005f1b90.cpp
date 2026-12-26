// FUN_005f1b90 -- 0x005F1B90 -- constructor of the class with vtable 0x00661C8C: base constructor 0x005F97D0, then set the vtable; returns this.
// Called by FUN_005f1540 (0x005F1575: `call 0x005F1B90`).
//
//   void* __thiscall FUN_005f1b90(void* this);      // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005F97D0(this);                    // __thiscall, no stack argument, plain RET; its result is not used (EAX is overwritten below)
//   [this] = 0x00661C8C ; return this ;
// Verified in the function lab (tests/lab/FUN_005f1b90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f1b90(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005F97D0, self);
    h2::wr<uint32_t>(self, 0, 0x00661C8Cu);
    return self;
}

} // namespace h2::impl

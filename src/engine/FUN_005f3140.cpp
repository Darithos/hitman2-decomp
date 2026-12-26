// FUN_005f3140 -- 0x005F3140 -- constructor of the class with vtable 0x00661E24: base constructor 0x005F97D0, then set the vtable; returns this.
//
//   void* __thiscall FUN_005f3140(void* this);      // plain RET, no stack argument (caller 0x005F25D5: `mov ecx,eax ; call`, result used)
//
//   0x005F97D0(this);                    // __thiscall, no stack argument, plain RET; its result is not used (EAX is overwritten below)
//   [this] = 0x00661E24 ; return this ;  // `mov eax,esi`: all of EAX = this
// Verified in the function lab (tests/lab/FUN_005f3140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f3140(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005F97D0, self);
    h2::wr<uint32_t>(self, 0, 0x00661E24u);
    return self;
}

} // namespace h2::impl

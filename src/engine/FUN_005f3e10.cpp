// FUN_005f3e10 -- 0x005F3E10 -- constructor of the class with vtable 0x00661F24: base constructor 0x005F97D0, clear three fields, set the vtable; returns this.
//
//   void* __thiscall FUN_005f3e10(void* this);      // plain RET, no stack argument (caller 0x005F45B4: `mov ecx,eax ; call ; mov esi,eax`, result used)
//
//   0x005F97D0(this);                    // __thiscall, no stack argument, plain RET; its result is not used (EAX is overwritten below)
//   [this+0x20] = 0 ; [this+0x14] = 0 ; [this+0x1C] = 0 ; [this] = 0x00661F24 ; return this ;     // `mov eax,esi`: all of EAX = this
// Verified in the function lab (tests/lab/FUN_005f3e10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f3e10(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005F97D0, self);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0, 0x00661F24u);
    return self;
}

} // namespace h2::impl

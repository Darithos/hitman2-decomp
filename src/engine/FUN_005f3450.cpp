// FUN_005f3450 -- 0x005F3450 -- constructor of the class with vtable 0x00661E50: base constructor 0x005ECB70, clear two fields, set the vtable and a flag byte; returns this.
//
//   void* __thiscall FUN_005f3450(void* this);      // plain RET, no stack argument (callers 0x005EB433, 0x005EB9E4: `mov ecx,eax ; call`, result used)
//
//   0x005ECB70(this);                    // __thiscall, no stack argument, plain RET; its result is not used (EAX is overwritten below)
//   [this+0xA274] = 0 (dword) ; [this+0xA273] = 0 (byte) ; [this] = 0x00661E50 ; [this+0xA27C] = 1 (byte) ; return this ;     // `mov eax,esi`: all of EAX = this
// Verified in the function lab (tests/lab/FUN_005f3450.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f3450(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005ECB70, self);
    h2::wr<uint32_t>(self, 0xA274, 0u);
    h2::wr<uint8_t>(self, 0xA273, 0u);
    h2::wr<uint32_t>(self, 0, 0x00661E50u);
    h2::wr<uint8_t>(self, 0xA27C, 1u);
    return self;
}

} // namespace h2::impl

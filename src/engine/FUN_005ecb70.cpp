// FUN_005ecb70 -- 0x005ECB70 -- constructor of the sound class with vtable 0x00661730 (callers: the constructors 0x005F13E3 / 0x005F23D3 / 0x005F3453 of the derived classes, `mov ecx,esi ; call`):
// run the base constructor 0x005F9830, clear four fields and install the vtable and two constants.
//
//   void* __thiscall FUN_005ecb70(void* this);        // plain RET, no stack argument; EAX = this (`xor eax,eax` is overwritten by `mov eax,esi` at the end: all of EAX)
//
//   0x005F9830(this);                                 // __thiscall, no stack argument, plain RET (its result, = this, is not used: EAX is cleared right after)
//   byte [this+0xA26D] = 0;  [this+0x8061] = 0;  [this+0xA269] = 0;  byte [this+0xA272] = 0;
//   [this] = 0x00661730;     [this+0x8055] = 8;   [this+0x801D] = 0x006C7050;   // 0x006C7050 is an immediate pointing into .data (address-of, not an access)
//   return this;
// The stores come AFTER the base constructor in this order (the base constructor writes the same fields: +0x8061, +0x801D, ...).
// Verified in the function lab (tests/lab/FUN_005ecb70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005ecb70(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005F9830, self);
    h2::wr<uint8_t>(self, 0xA26D, 0u);
    h2::wr<uint32_t>(self, 0x8061, 0u);
    h2::wr<uint32_t>(self, 0xA269, 0u);
    h2::wr<uint8_t>(self, 0xA272, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x00661730u);
    h2::wr<uint32_t>(self, 0x8055, 8u);
    h2::wr<uint32_t>(self, 0x801D, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006C7050))));
    return self;
}

} // namespace h2::impl

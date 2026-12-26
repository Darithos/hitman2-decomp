// FUN_0055b000 -- 0x0055B000 -- winevents.h (inline): constructor of the window-event holder: runs the base constructor 0x00531000, zeroes the event fields, stores the vtable 0x0065CE10 and clears the five 12-byte event slots.
//
//   void* __thiscall FUN_0055b000(void* this);             // plain RET, no stack argument; ECX = this (`mov esi,ecx`); EAX = this
//
//   0x00531000(ecx = this);                                   // base constructor (SEH-framed, plain RET)
//   dwords 0 at [this+0x6E] [+0x72] [+0x76] [+0x7A] [+0x96] [+0x26A2] [+0x26A6] [+0x26AA] [+0x26AE] [+0x26B2]; bytes 0 at [+0x2769] [+0x276A] [+0x276C];  [this] = 0x0065CE10;
//   five dwords 0 at [this+0x7E .. +0x8E];   for (k = 0, p = this+0x26F2; k < 5; ++k, p += 12) { [p+4] = [p] = [p-4] = 0; }
//   dwords 0 at [this+0x2732] [+0x272E] [+0x272A] [+0x273E] [+0x273A] [+0x2736] [+0x274A] [+0x2746] [+0x2742] [+0x2756] [+0x2752] [+0x274E];   return this;
//
// Written as C++ (straight-line stores in the original's order). EAX = this (`mov eax,esi`). The base constructor is a direct callee (plain-RET thiscall; its own SEH frame is its business).
// Verified in the function lab (tests/lab/FUN_0055b000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0055b000(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00531000, self);
    static const uint32_t d1[] = {0x6E, 0x72, 0x76, 0x7A, 0x96, 0x26A2, 0x26A6, 0x26AA, 0x26AE, 0x26B2};
    for (uint32_t o : d1) h2::wr<uint32_t>(self, o, 0u);
    h2::wr<uint8_t>(self, 0x2769, 0);
    h2::wr<uint8_t>(self, 0x276A, 0);
    h2::wr<uint8_t>(self, 0x276C, 0);
    h2::wr<uint32_t>(self, 0, 0x0065CE10u);
    for (uint32_t k = 0; k < 5; ++k) h2::wr<uint32_t>(self, 0x7E + 4 * k, 0u);
    uint8_t* p = static_cast<uint8_t*>(self) + 0x26F2;
    for (int k = 0; k < 5; ++k, p += 12) {
        h2::wr<uint32_t>(p, 4, 0u);
        h2::wr<uint32_t>(p, 0, 0u);
        h2::wr<uint32_t>(p, static_cast<uintptr_t>(-4), 0u);
    }
    static const uint32_t d2[] = {0x2732, 0x272E, 0x272A, 0x273E, 0x273A, 0x2736, 0x274A, 0x2746, 0x2742, 0x2756, 0x2752, 0x274E};
    for (uint32_t o : d2) h2::wr<uint32_t>(self, o, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

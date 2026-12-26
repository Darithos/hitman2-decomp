// FUN_00410d40 -- 0x00410D40 -- sysinput.cpp: constructor of a small input-device record class (vtable 0x0063BBFC): stores the one argument at this+4, zeroes the five link slots at this+0x0C + 0x18*i,
// the 0x78-byte block this+8..this+0x7F and the fields +0x80 / +0x88 / +0x8C / +0x90 (byte), and stores the vtable.
//
//   uint32_t __thiscall FUN_00410d40(void* this, uint32_t a);   // RET 4 (ECX = this read first: `mov edx,ecx`); EAX = this (`mov eax,edx` just before the pop / ret)
//
//   for (i = 0; i != 5; ++i) [this + 0x0C + 0x18*i] = 0;      // `lea eax,[edi+4]` with edi = this+8, ECX = 5 down to 0, step 0x18
//   [this+4] = a;  [this+0x80] = 0;  byte [this+0x90] = 0;  [this] = 0x0063BBFC;
//   rep stosd(this+8, 0, 0x1E);                               // this+8 .. this+0x7F  (the five zero stores above fall inside it: their order is kept anyway)
//   [this+0x8C] = 0;  [this+0x88] = 0;  return this;
//
// Plain C++: no EAX subtlety (EAX = this at the ret on the only path), no calls, no globals; string op `rep stosd` written as a zero fill of 0x78 bytes.
// Verified in the function lab (tests/lab/FUN_00410d40.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00410d40(void* self, void* /*edx*/, uint32_t a) {
    for (uint32_t i = 0; i != 5u; ++i) h2::wr<uint32_t>(self, 0x0C + 0x18 * i, 0u);
    h2::wr<uint32_t>(self, 0x04, a);
    h2::wr<uint32_t>(self, 0x80, 0u);
    h2::wr<uint8_t>(self, 0x90, 0);
    h2::wr<uint32_t>(self, 0x00, 0x0063BBFCu);
    std::memset(static_cast<uint8_t*>(self) + 8, 0, 0x1E * 4);
    h2::wr<uint32_t>(self, 0x8C, 0u);
    h2::wr<uint32_t>(self, 0x88, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

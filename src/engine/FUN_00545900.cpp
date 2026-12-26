// FUN_00545900 -- 0x00545900 -- constructor of a small embedded object (called on the sub-object at +0xCDA of an owner from FUN_00534CC0 at 0x00534E33 (`lea ecx,[esi+0xcda]`) and from FUN_0054A410 at 0x0054A57A): zero its fields, store
// the vtable 0x0065B7B8 and run the 0x005C2BE0 initialiser on the block at this+0x67. Returns this.
//
//   void* __thiscall FUN_00545900(void* this);     // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   this+4 = 0 (dword);  this+8 = 0 (dword);                      // stores of the zeroed EAX, in this order
//   this[0x58] = this[0x59] = this[0x5A] = 0 (bytes);
//   this+0x5B = 0;  this+0x5F = 0;  this+0x63 = 0 (dwords);
//   [this] = 0x0065B7B8;                                          // vtable pointer
//   0x005C2BE0(this + 0x67);                                      // __thiscall, no stack argument, plain RET (result not used: `mov eax,esi` follows)
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00545900.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00545900(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint8_t>(self, 0x58, 0);
    h2::wr<uint8_t>(self, 0x59, 0);
    h2::wr<uint8_t>(self, 0x5A, 0);
    h2::wr<uint32_t>(self, 0x5B, 0u);
    h2::wr<uint32_t>(self, 0x5F, 0u);
    h2::wr<uint32_t>(self, 0x63, 0u);
    h2::wr<uint32_t>(self, 0, 0x0065B7B8u);
    h2::callThis<uint32_t>(0x005C2BE0, static_cast<uint8_t*>(self) + 0x67);
    return self;
}

} // namespace h2::impl

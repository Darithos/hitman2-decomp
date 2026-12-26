// FUN_004b4c00 -- 0x004B4C00 -- constructor of a routine class (vtable 0x0064EB18): run the base constructor 0x0048AF30, set flag 0x20, clear three fields, install the vtable. Returns this.
// Caller: FUN_004b5590 0x004B55BA (the SEH-protected wrapper, `mov ecx,esi`-style, nothing pushed).
//
//   void* __thiscall FUN_004b4c00(void* this);          // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0048AF30(this);                 // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead (EAX is overwritten by `xor eax,eax`)
//   this->0x08 |= 0x20;
//   this->0x6E = 0;  this->0x9C = 0;  this->0xA0 = 0;
//   this->0x00 = 0x0064EB18;          // vtable
//   return this;
//
// Verified in the function lab (tests/lab/FUN_004b4c00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004b4c00(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0048AF30, self);
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) | 0x20u);
    h2::wr<uint32_t>(self, 0x6E, 0u);
    h2::wr<uint32_t>(self, 0x9C, 0u);
    h2::wr<uint32_t>(self, 0xA0, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x0064EB18u);
    return self;
}

} // namespace h2::impl

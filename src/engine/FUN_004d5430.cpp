// FUN_004d5430 -- 0x004D5430 -- constructor body of HM2CheckInsideMulti (called by the SEH wrapper FUN_004d5890 at 0x004D58BA): run the base constructor 0x0048AF30, set flag 0x20 in the
// dword at +8, zero the pointers at +0x6E / +0x7C / +0x180 and store the class vtable 0x006532D8 into [this]. Returns this.
//
//   void* __thiscall FUN_004d5430(void* this);   // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0048AF30(this);                  // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead (EAX is overwritten by `xor eax,eax`)
//   [this+8] |= 0x20;                  // read-modify-write AFTER the call
//   [this+0x6E] = [this+0x7C] = [this+0x180] = 0;     // dword stores (+0x6E is an odd offset: packed class)
//   [this] = 0x006532D8;               // the vtable
//   return this;
//
// Convention from the asm: ECX read first (`mov esi,ecx`), plain RET, no stack argument read.
// Verified in the function lab (tests/lab/FUN_004d5430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004d5430(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0048AF30, self);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) | 0x20u);
    h2::wr<uint32_t>(self, 0x6E, 0u);
    h2::wr<uint32_t>(self, 0x7C, 0u);
    h2::wr<uint32_t>(self, 0x180, 0u);
    h2::wr<uint32_t>(self, 0, 0x006532D8u);
    return self;
}

} // namespace h2::impl

// FUN_00503c40 -- 0x00503C40 -- constructor-style initialiser of a small object: store the vtable 0x00656AD4 at this+0, the float 10.0 (0x41200000) at this+4, and the function pointer
// 0x00503BF0 into the global 0x006ABD20. Returns this. Callers: ZBoid_ctor 0x004F55A3 and ZTRACKLNKHM2 0x0050937C (plain `call`, ECX = the member object).
//
//   void* __thiscall FUN_00503c40(void* this);       // plain RET, no stack argument; EAX = this (`mov eax,ecx` first, never overwritten: all of EAX)
//
//   this->vtable = 0x00656AD4;  this->f4 = 10.0f (raw dword 0x41200000);  [0x006ABD20] = 0x00503BF0;  return this;
//
// Verified in the function lab (tests/lab/FUN_00503c40.cpp): the global 0x006ABD20 is declared (written, compared). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00503c40(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x00656AD4u);
    h2::wr<uint32_t>(self, 4, 0x41200000u);
    h2::gset<uint32_t>(0x006ABD20, 0x00503BF0u);
    return self;
}

} // namespace h2::impl

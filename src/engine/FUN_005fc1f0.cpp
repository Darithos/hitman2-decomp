// FUN_005fc1f0 -- 0x005FC1F0 -- constructor of the class with vtable 0x006622CC: base constructor 0x005FBD10, vtable 0x006622CC, clear [this+8 .. this+0x4F], set two float defaults. Returns this.
//
//   void* __thiscall FUN_005fc1f0(void* this);            // plain RET, no stack argument (callers 0x005F3925, 0x005F3AD5, 0x005F3DB0, 0x005F4ED3: `mov ecx,eax ; call`, EAX = result used)
//
//   0x005FBD10(this);                                     // __thiscall, plain RET (writes [this]=0x66228C, [this+4]=0; leaves ECX / EDX alone: the original does `mov edx,ecx` BEFORE it)
//   [this] = 0x006622CC ;
//   memset(this+8, 0, 0x48) ;                             // `xor eax,eax ; mov ecx,0x12 ; lea edi,[edx+8] ; rep stosd`
//   [this+0x38] = 0 ; [this+0x4C] = 0 ; [this+0x24] = 0x3E800000 (0.25f) ; [this+0x28] = 0x3F000000 (0.5f) ;
//   return this ;                                         // `mov eax,edx`: all of EAX
//
// Verified in the function lab (tests/lab/FUN_005fc1f0.cpp; the mock of 0x005FBD10 preserves ECX and EDX like the real one). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005fc1f0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005FBD10, self);
    h2::wr<uint32_t>(self, 0, 0x006622CCu);
    for (uintptr_t off = 8; off < 8 + 0x48; off += 4) h2::wr<uint32_t>(self, off, 0u);
    h2::wr<uint32_t>(self, 0x38, 0u);
    h2::wr<uint32_t>(self, 0x4C, 0u);
    h2::wr<uint32_t>(self, 0x24, 0x3E800000u);
    h2::wr<uint32_t>(self, 0x28, 0x3F000000u);
    return self;
}

} // namespace h2::impl

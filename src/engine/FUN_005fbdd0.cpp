// FUN_005fbdd0 -- 0x005FBDD0 -- constructor of the class with vtable 0x006622A0: base constructor 0x005FBD10, then vtable 0x006622A0 and [this+8] = 0. Returns this.
//
//   void* __thiscall FUN_005fbdd0(void* this);            // plain RET, no stack argument (caller 0x005F3F40: `mov ecx,eax ; call`, EAX = result used)
//
//   0x005FBD10(this);                                     // __thiscall, plain RET (writes [this]=0x66228C, [this+4]=0; leaves ECX and EDX alone: the original relies on ECX surviving it)
//   [this] = 0x006622A0 ;  [this+8] = 0 ;  return this ;  // `mov eax,ecx`: all of EAX
//
// Verified in the function lab (tests/lab/FUN_005fbdd0.cpp; the mock of 0x005FBD10 preserves ECX like the real one). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005fbdd0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005FBD10, self);
    h2::wr<uint32_t>(self, 0, 0x006622A0u);
    h2::wr<uint32_t>(self, 8, 0u);
    return self;
}

} // namespace h2::impl

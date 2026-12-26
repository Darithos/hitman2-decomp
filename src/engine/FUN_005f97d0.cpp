// FUN_005f97d0 -- 0x005F97D0 -- constructor of the second sound class (callers 0x005F1B93, 0x005F3143, 0x005F3E13: `mov esi,ecx ; call`): base constructor, then vtable 0x006621AC and this[3] = 0.
//
//   void* __thiscall FUN_005f97d0(void* this);       // plain RET, no stack argument; EAX = this (`mov eax,ecx`, all of EAX)
//
//   0x005F9780(this);                  // __thiscall, no stack argument, plain RET; it does not touch ECX, which the original reuses afterwards
//   this[0] = 0x006621AC;  this[3] = 0;                // [this + 0xC]
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005f97d0.cpp; the mock of 0x005F9780 is naked and keeps ECX like the real callee). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f97d0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005F9780, self);
    h2::wr<uint32_t>(self, 0, 0x006621ACu);
    h2::wr<uint32_t>(self, 0xC, 0u);
    return self;
}

} // namespace h2::impl

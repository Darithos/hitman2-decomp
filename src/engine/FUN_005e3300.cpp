// FUN_005e3300 -- 0x005E3300 -- scalar deleting destructor (slot 0 of the class with vtable 0x006612F8): run the destructor body (0x005E3320 = `jmp 0x005E1160`) and, when bit 0 of the flag is set, free the object.
//
//   void* __thiscall FUN_005e3300(void* this, uint32_t flags);       // RET 4 (data ref 0x006612F8: vtable slot 0, no direct caller); EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005E3320(this);                         // a 5-byte thunk `jmp 0x005E1160`: __thiscall, no stack argument, plain RET (the target reads ECX: `mov esi,ecx`); result dead
//   if (flags & 1) 0x005F4400(this);          // operator delete: __cdecl, `push esi ; call ; add esp,4`; result dead
//   return this;
// Verified in the function lab (tests/lab/FUN_005e3300.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005e3300(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005E3320, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl

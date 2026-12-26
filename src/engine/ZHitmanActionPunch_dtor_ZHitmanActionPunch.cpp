// ZHitmanActionPunch_dtor_ZHitmanActionPunch -- 0x00521950 -- scalar deleting destructor of ZHitmanActionPunch (referenced only from its vtable slot): run the destructor body 0x00521970 (the Punch destructor body: a SEH frame that stores the class vtable 0x006591C8, tests a virtual flag of the hitman at this+8 and clears two bytes of it, then stores the base vtable 0x0064B380)
// and, when bit 0 of the flag argument is set, free the object with 0x004029D0 (operator delete). Returns this.
//
//   void* __thiscall ZHitmanActionPunch_dtor_ZHitmanActionPunch(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x00521970(this);                  // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead
//   if (flags & 1) 0x004029D0(this);   // __cdecl (plain RET, `add esp,4` after the call, reads no ECX), one stack argument; its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZHitmanActionPunch_dtor_ZHitmanActionPunch.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanActionPunch_dtor_ZHitmanActionPunch(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00521970, self);
    if (flags & 1u) h2::callCdecl<void>(0x004029D0, self);
    return self;
}

} // namespace h2::impl

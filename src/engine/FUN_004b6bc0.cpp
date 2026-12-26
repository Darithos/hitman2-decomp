// FUN_004b6bc0 -- 0x004B6BC0 -- scalar deleting destructor (slot 0 of the class with the vtable that holds it at 0x0064ECAC): run the destructor body 0x005CB080 and, when bit 0 of
// the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_004b6bc0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005CB080(this);                                 // __thiscall, no stack argument, plain RET (reads ECX first; its result is dead)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Only referenced from a vtable (data ref 0x0064ECAC), so the convention comes from the asm: ECX read first, RET 4, the flag tested with `test byte ptr [esp+8],1` (low byte only).
// Verified in the function lab (tests/lab/FUN_004b6bc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004b6bc0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005CB080, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl

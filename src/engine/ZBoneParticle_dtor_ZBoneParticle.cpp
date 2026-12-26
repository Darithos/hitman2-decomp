// ZBoneParticle_dtor_ZBoneParticle -- 0x0042CF10 -- scalar deleting destructor of ZBoneParticle (vtable slot 0 at 0x0063FA6C): run the destructor body and, when bit 0 of the
// flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZBoneParticle_dtor_ZBoneParticle(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0042CF30(this);                          // __thiscall, no stack argument, plain RET (`mov [ecx],0x63F870 ; jmp 0x00455150` -> ... -> 0x0043BB50, plain RET); result dead
//   if (flags & 1) 0x0043EE40(this);           // operator-delete style helper: __cdecl, `push esi ; call ; add esp,4` (plain RET); result dead
//   return this;
//
// Only referenced from the vtable at 0x0063FA6C (no direct caller), so the convention is decided from the asm: `mov esi,ecx` (this), `test byte [esp+8],1` after one push = the first
// stack argument, `ret 4`.
// Verified in the function lab (tests/lab/ZBoneParticle_dtor_ZBoneParticle.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZBoneParticle_dtor_ZBoneParticle(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0042CF30, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl

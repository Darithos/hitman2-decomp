// ZHitmanActionStab_ExecuteStabFirstPersonMode -- 0x00523870 -- play the first-person stab: call vf133 on the hitman at this+0x10 with this+8 and four constants, then hand the result to the
// 0x0047B880 helper (with 4.0f, a callback address and 0).
//
//   uint32_t __thiscall ZHitmanActionStab_ExecuteStabFirstPersonMode(void* this);   // plain RET, no stack argument; EAX = the result of 0x0047B880 (all of EAX)
//
//   actor = [this+0x10];  id = [this+8];
//   r = actor->vf133(id, 1, 0, 0x41300000 /*11.0f*/, 0x3F800000 /*1.0f*/);   // call [vt+0x214]: FIVE stack arguments (ZHITMAN2 slot 133 = 0x0047EE20, RET 0x14)
//   return 0x0047B880(r /*ECX*/, 0x40800000 /*4.0f*/, 0x00528210, 0);       // __thiscall, RET 0xC (3 stack arguments); the last call's EAX is returned
//
// The caller (Execute, 0x00523388) calls it as a method, nothing pushed. The pushes `3f800000, 41300000` before the virtual call are its 4th/5th arguments (the slot target pops 0x14).
// Callee-EAX: 0x0047B880 ends in `sub eax,4 ... ret 0xC` on its only path: the full EAX is written, a plain call keeps it (the vf133 result only reaches ECX).
// Verified in the function lab (tests/lab/ZHitmanActionStab_ExecuteStabFirstPersonMode.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHitmanActionStab_ExecuteStabFirstPersonMode(void* self, void* /*edx*/) {
    void* const actor = h2::rdp(self, 0x10);
    const uint32_t id = h2::rd<uint32_t>(self, 0x08);
    const uint32_t r = h2::vcall<uint32_t>(actor, 133, id, 1u, 0u, 0x41300000u, 0x3F800000u);
    return h2::callThis<uint32_t>(0x0047B880, reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0x40800000u, 0x00528210u, 0u);
}

} // namespace h2::impl

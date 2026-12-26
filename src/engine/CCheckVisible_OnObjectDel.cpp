// CCheckVisible_OnObjectDel -- 0x0048DF80 -- "an object was deleted" notification of CCheckVisible (referenced only from the vtable slot at 0x0064BCC8): forward the argument to
// 0x0048E8B0 and return 0.
//
//   uint32_t __thiscall CCheckVisible_OnObjectDel(void* this, uint32_t a1);   // RET 4; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   0x0048E8B0(this, a1);      // __thiscall, one stack argument, RET 4; its result is dead
//   return 0;
//
// Verified in the function lab (tests/lab/CCheckVisible_OnObjectDel.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_OnObjectDel(void* self, void* /*edx*/, uint32_t a1) {
    h2::callThis<uint32_t>(0x0048E8B0, self, a1);
    return 0u;
}

} // namespace h2::impl

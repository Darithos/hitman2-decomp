// FUN_005f9550 -- 0x005F9550 -- release a {object*, buffer*} pair: delete the object through its vtable, free the buffer, clear both fields (a no-op when this[0] is null).
//
//   uint32_t __thiscall FUN_005f9550(void* this);    // plain RET, no stack argument (callers 0x005F94CA, 0x005F932C: `mov ecx,esi ; call`, EAX unused there)
//
//   obj = this[0];
//   if (obj) { obj->vf0(1);                     // call [[obj]+0], one stack argument (scalar deleting destructor, `push 1`), result dead
//              0x005F4400(this[1]);             // operator_delete: __cdecl, `push ecx ; call ; add esp,4`; this[1] is RE-READ after the virtual call
//              this[0] = 0; this[1] = 0; }
//
// EAX AT THE RET: null path = the CALLER's EAX unchanged (nothing writes EAX), hence `entryEax` (the hook stub passes the caller's EAX in EDX); non-null path = the result of
// 0x005F4400 (its first instruction is `mov eax,[0x006643CC]`, so it always writes EAX itself: a plain call is right).
// Verified in the function lab (tests/lab/FUN_005f9550.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9550(void* self, uint32_t entryEax) {
    void* const obj = h2::rdp(self, 0);
    if (!obj) return entryEax;
    h2::vcall<uint32_t>(obj, 0, 1u);
    const uint32_t r = h2::callCdecl<uint32_t>(0x005F4400, h2::rd<uint32_t>(self, 4));
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    return r;
}

} // namespace h2::impl

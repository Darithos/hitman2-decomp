// FUN_00552400 -- 0x00552400 -- key handler of an optionsmenu.cpp menu class (vtable slot 38 of the vtable 0x0065C788 that the constructor stores at 0x00552346; its scalar deleting
// destructor is FUN_005525B0; no direct caller): hand the key to the base handler 0x0054C6C0 and report AL = 0.
//
//   uint32_t __thiscall FUN_00552400(void* this, uint32_t key);    // RET 4; EAX = (result of 0x0054C6C0) with AL cleared (`xor al,al`), bits 8..31 kept
//
//   r = 0x0054C6C0(this, key);                   // __thiscall, RET 4; ECX is still the caller's `this` (the function never touches ECX: `mov eax,[esp+4] ; push eax ; call`)
//   return r & 0xFFFFFF00;                       // `xor al,al`: only AL is written, so bits 8..31 are the callee's
//
// Callee-EAX: 0x0054C6C0 starts `mov eax,[esp+4]`, so the EAX it was called with never reaches its ret: a plain call is exact.
// Verified in the function lab (tests/lab/FUN_00552400.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00552400(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t r = h2::callThis<uint32_t>(0x0054C6C0, self, key);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl

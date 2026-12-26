// FUN_00405b50 -- 0x00405B50 -- dword property setter: when arg differs from the (unaligned) dword at this+0xFB, store it and call the notifier 0x00405780(label, arg).
//
//   uint32_t __thiscall FUN_00405b50(void* this, uint32_t arg);    // RET 4
//
//   eax = arg ; if ([this+0xFB] == arg) return eax;                                 // EAX = arg
//   [this+0xFB] = arg ; return 0x00405780(this /*ECX*/, 0x00680F10 /*address of a .data string*/, arg)   // __thiscall RET 8
// Callee-EAX: 0x00405780 writes EAX in full on every path (SEH formatter ending in 0x005B28D0), so its result is returned as is.
// Verified in the function lab (tests/lab/FUN_00405b50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00405b50(void* self, void* /*edx*/, uint32_t arg) {
    if (h2::rd<uint32_t>(self, 0xFB) == arg) return arg;
    h2::wr<uint32_t>(self, 0xFB, arg);
    return h2::callThis<uint32_t>(0x00405780, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00680F10))), arg);
}

} // namespace h2::impl

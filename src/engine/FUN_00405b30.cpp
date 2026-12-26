// FUN_00405b30 -- 0x00405B30 -- byte property setter: when (byte)arg differs from the byte at this+0xFF, store it and call the notifier 0x004058E0(label, arg).
//
//   uint32_t __thiscall FUN_00405b30(void* this, uint32_t arg);    // RET 4; callers: `setnz cl ; push ecx ; mov ecx,obj ; call` (the pushed dword has junk in bits 8..31: all 32 bits are passed on)
//
//   eax = arg ; if ([this+0xFF] == (uint8_t)arg) return eax;                        // EAX = arg (the full dword)
//   [this+0xFF] = (uint8_t)arg ; return 0x004058E0(this /*ECX*/, 0x00680F20 /*address of a .data string*/, arg)   // __thiscall RET 8
// Callee-EAX: 0x004058E0 writes EAX in full on every path (SEH formatter ending in 0x005B28D0), so its result is returned as is.
// Verified in the function lab (tests/lab/FUN_00405b30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00405b30(void* self, void* /*edx*/, uint32_t arg) {
    if (h2::rd<uint8_t>(self, 0xFF) == static_cast<uint8_t>(arg)) return arg;
    h2::wr<uint8_t>(self, 0xFF, static_cast<uint8_t>(arg));
    return h2::callThis<uint32_t>(0x004058E0, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00680F20))), arg);
}

} // namespace h2::impl

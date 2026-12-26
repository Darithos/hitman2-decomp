// FUN_00405240 -- 0x00405240 -- byte property setter: when (byte)arg differs from the byte at this+0xF9, store it and call the notifier 0x004058E0(label, arg).
//
//   uint32_t __thiscall FUN_00405240(void* this, uint32_t arg);    // RET 4; callers: `setnz al ; push eax ; mov ecx,obj ; call` (upper bits of the pushed dword are junk: all 32 bits are passed on)
//
//   eax = arg ; if ([this+0xF9] == (uint8_t)arg) return eax;                        // EAX = arg (the full dword)
//   [this+0xF9] = (uint8_t)arg ; return 0x004058E0(this /*ECX*/, 0x00680D84 /*address of a .data string*/, arg)   // __thiscall RET 8, the FULL dword is pushed
// Callee-EAX: 0x004058E0 is a SEH-framed formatter ending in 0x005B28D0 (`mov eax,[ecx]` first): EAX is written in full on every path, so its result is returned as is.
// Verified in the function lab (tests/lab/FUN_00405240.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00405240(void* self, void* /*edx*/, uint32_t arg) {
    if (h2::rd<uint8_t>(self, 0xF9) == static_cast<uint8_t>(arg)) return arg;
    h2::wr<uint8_t>(self, 0xF9, static_cast<uint8_t>(arg));
    return h2::callThis<uint32_t>(0x004058E0, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00680D84))), arg);
}

} // namespace h2::impl

// FUN_005bc1e0 -- 0x005BC1E0 -- set or clear the flag bit 0x2000 of this object through the flag-update routine 0x005BBFA0: flag != 0 -> (0x2000, 0), flag == 0 -> (0, 0x2000).
//
//   uint32_t __thiscall FUN_005bc1e0(void* this, uint8_t flag);        // RET 4; EAX = the result of 0x005BBFA0 (full EAX; the argument is tested as a BYTE: `mov al,[esp+4]`)
//
//   if ((uint8_t)flag != 0) return 0x005BBFA0(this /*ECX*/, 0x2000, 0);        // `push 0 ; push 0x2000 ; call` : C arguments (0x2000, 0)
//   else                    return 0x005BBFA0(this /*ECX*/, 0, 0x2000);        // `push 0x2000 ; push 0 ; call`: C arguments (0, 0x2000)
//
// 0x005BBFA0 is __thiscall with TWO stack arguments (`RET 8`, ECX = this is its `esi`): its pop count is read from its own asm. CALLEE-EAX: the original enters the call with EAX = (caller's EAX & 0xFFFFFF00) | flag,
// and 0x005BBFA0 writes EAX on EVERY path (all paths pass 0x005BBFFB `mov eax,edi ; or eax,ebp`), so the caller's EAX can never come back and a plain call returns exactly its result.
// Convention from the asm (reads only the stack byte, ECX is passed on to the callee) and the caller (Init 0x004B70F3: `push flag ; call`): __thiscall, one stack argument, RET 4.
// Verified in the function lab (tests/lab/FUN_005bc1e0.cpp): the callee is mocked (random full EAX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bc1e0(void* self, void* /*edx*/, uint32_t flag) {
    if ((flag & 0xFFu) != 0u) return h2::callThis<uint32_t>(0x005BBFA0, self, 0x2000u, 0u);
    return h2::callThis<uint32_t>(0x005BBFA0, self, 0u, 0x2000u);
}

} // namespace h2::impl

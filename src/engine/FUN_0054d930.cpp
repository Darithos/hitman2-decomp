// FUN_0054d930 -- 0x0054D930 -- key/message handler of the main-menu window class (vtable data 0x0065BF00; source file mainmenu.cpp): ignored while the child window's flag 0x800 is set,
// 0x105 is swallowed, everything else goes to 0x0054C6C0.
//
//   uint32_t __thiscall FUN_0054d930(void* this, uint32_t key);   // RET 4; EAX: see below
//
//   f = [[[this+0x6E] + 8] + 0x3C];                      // three dependent dword loads
//   if (f & 0x800) return f & 0xFFFFFF00;                // `test ah,8 ; jnz` -> `xor al,al ; ret 4`: AL = 0, the upper 24 bits of EAX are the loaded dword's
//   if (key == 0x105) return 0x101;                      // `mov eax,[esp+4]` (=0x105) ; `mov al,1 ; ret 4`
//   return 0x0054C6C0(this, key);                        // `mov [esp+4],eax ; jmp 0x0054C6C0`: a plain 5-byte tail jump, ECX and the stack argument untouched (the store rewrites the same value)
//
// Callee 0x0054C6C0: __thiscall, one stack argument (RET 4), reads ECX; its first instruction is `mov eax,[esp+4]`, so it writes all of EAX before any path can return: no entry-EAX
// dependence, a plain call returns its EAX (callee-EAX rule satisfied). The vtable slot is 38 of the class whose constructor stores 0x0065BE68 ((0x0065BF00-0x0065BE68)/4); no direct caller.
// Verified in the function lab (tests/lab/FUN_0054d930.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0054d930(void* self, void* /*edx*/, uint32_t key) {
    const void* o1 = h2::rdp(self, 0x6E);
    const void* o2 = h2::rdp(o1, 8);
    const uint32_t f = h2::rd<uint32_t>(o2, 0x3C);
    if (f & 0x800u) return f & 0xFFFFFF00u;
    if (key == 0x105u) return 0x101u;
    return h2::callThis<uint32_t>(0x0054C6C0, self, key);
}

} // namespace h2::impl

// FUN_005fa330 -- 0x005FA330 -- vtable slot 9 (0x006616F4) of the class with vtable 0x006616D0; also called directly from FUN_005ec6d0 (0x005EC6D3: `mov esi,ecx ; call`): bump a counter in the
// owner object, clear three fields, return the state dword.
//
//   uint32_t __thiscall FUN_005fa330(void* this);                    // plain RET, no stack argument; EAX = [this+0x61] (read after the counter was incremented)
//
//   p = [this+8] ;                       // owner object
//   ++[p+0x8018] ;                       // dword read-modify-write (the original also loads [p+0x8018] into EDX and [this+0x4D] into ESI first: dead loads, EDX/ESI are rewritten/restored)
//   state = [this+0x61] ;                // full dword (EAX)
//   [this+0x66] = 0 ; [this+0x69] = 0 ; [this+0x4D] = 0 ;      // two bytes, one dword
//   return state ;                       // `cmp eax,3 ; ... ; jmp 0x005FA36B` jumps to a bare `ret` INSIDE this function (0x005FA36B is not a function start: the compare result is not used;
//                                        // the bytes 0x005FA35E..0x005FA36A, `je`-guarded stores through [this+0x21], are not reached from here)
// The padding NOPs and the dead loads look like a patched/obfuscated build; reproduced as the observable behaviour only.
// Verified in the function lab (tests/lab/FUN_005fa330.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa330(void* self, void* /*edx*/) {
    void* const owner = h2::rdp(self, 8);
    h2::wr<uint32_t>(owner, 0x8018, h2::rd<uint32_t>(owner, 0x8018) + 1u);
    const uint32_t state = h2::rd<uint32_t>(self, 0x61);
    h2::wr<uint8_t>(self, 0x66, 0u);
    h2::wr<uint8_t>(self, 0x69, 0u);
    h2::wr<uint32_t>(self, 0x4D, 0u);
    return state;
}

} // namespace h2::impl

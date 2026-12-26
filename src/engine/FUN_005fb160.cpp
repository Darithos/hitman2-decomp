// FUN_005fb160 -- 0x005FB160 -- vtable slot 4 (0x006617EC) of the class with vtable 0x006617DC: copy a file name into the object, open it, keep the handle.
//
//   uint32_t __thiscall FUN_005fb160(void* this, const char* name);  // RET 4; EAX = the result of 0x005A1C68 (the handle, also stored at +0x28E)
//
//   0x005FAF00(this, name) ;                                        // __thiscall, one stack argument (RET 4): strcpy to this+0x182; its result is dead
//   h = 0x005A1C68(this+0x182, 0x00683520) ;                        // __cdecl, two arguments (`push 0x683520 ; push ecx ; call ; add esp,8`): CRT fopen-style (filename, mode); the address 0x00683520 is a
//                                                                   // constant string in .data, passed by address (not read)
//   [this+0x28E] = h ;
//   return h ;
//
// Callee-EAX (R1): 0x005A1C68 is `push 0x40 ; push [esp+0xC] ; push [esp+0xC] ; call 0x005A1C48 ; add esp,0xC ; ret` and 0x005A1C48 ends in `call 0x005A6977 ; add esp,0x10 ; ret` or returns
// the 0 of `test eax,eax ; jnz` (CRT _fsopen: writes EAX on every path), so the result is a full EAX and no preload is needed (inferred from the asm of both, not run).
// Verified in the function lab (tests/lab/FUN_005fb160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb160(void* self, void* /*edx*/, const char* name) {
    h2::callThis<uint32_t>(0x005FAF00, self, name);
    void* const buf = static_cast<uint8_t*>(self) + 0x182;
    const uint32_t h = h2::callCdecl<uint32_t>(0x005A1C68, buf, h2::gaddr(0x00683520));
    h2::wr<uint32_t>(self, 0x28E, h);
    return h;
}

} // namespace h2::impl

// FUN_005b6f10 -- 0x005B6F10 -- return the first dword of the object passed as the only stack argument (census r1225 row; a vtable slot only: the dword
// 0x0065F518 inside the table the prep lists, 0x0065F4B8; no direct caller).
//
//   uint32_t __thiscall FUN_005b6f10(void* this, void* p);     // RET 4; ECX is NOT read; EAX = [p] (all 32 bits)
//
// Convention from the bytes: reads only [esp+4], ends in `ret 4`; ECX and EDX are never read, so the stdcall form with unread placeholders.
// Verified in the function lab (tests/lab/FUN_005b6f10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6f10(void* /*ecx*/, void* /*edx*/, void* p) {
    return h2::rd<uint32_t>(p, 0);
}

} // namespace h2::impl

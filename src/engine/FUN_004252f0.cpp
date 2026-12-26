// FUN_004252f0 -- 0x004252F0 -- return the dword at offset 0x10 of the object passed as the only stack argument (census r1225 row; a vtable slot only: the
// dword 0x0063F590 = slot 8 of the vtable 0x0063F570 that the constructor 0x004243A0 stores (`mov [eax],0x63f570`); no direct caller).
//
//   uint32_t __thiscall FUN_004252f0(void* this, void* p);     // RET 4; ECX is NOT read; EAX = [p+0x10] (all 32 bits)
//
// Convention from the bytes: reads only [esp+4], ends in `ret 4`; ECX and EDX are never read, so the stdcall form with unread placeholders.
// Verified in the function lab (tests/lab/FUN_004252f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004252f0(void* /*ecx*/, void* /*edx*/, void* p) {
    return h2::rd<uint32_t>(p, 0x10);
}

} // namespace h2::impl

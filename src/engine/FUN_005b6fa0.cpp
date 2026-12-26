// FUN_005b6fa0 -- 0x005B6FA0 -- iozip.cpp (module guess, census r1225): returns bit 4 (0x10) of the dword at +0xC of the object its argument points at.
//
//   uint32_t __stdcall FUN_005b6fa0(void** a);   // RET 4; ECX not read (written by `mov ecx,[eax]`); EAX = [[a]+0xC] & 0x10 (all 32 bits: 0 or 0x10)
//
// Referenced from a slot of the table at 0x0065F4B8 and the dword at 0x0065F52C (a vtable of the iozip module: neighbours 0x005B6F20 .. 0x005B76C0); no direct
// caller. As a vtable slot it is reached as __thiscall with one stack argument; it never reads ECX, so the stack shape is that of __stdcall(a): declared in the
// __fastcall(ecx, edx, a) form with both registers unread. ECX is clobbered by the original ([a]): scratch, no caller can rely on it.
// Size 15 (capstone: 0x005B6FA0..0x005B6FAE, ends in `ret 4`). Verified in the function lab (tests/lab/FUN_005b6fa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6fa0(void* /*ecx*/, void* /*edx*/, void** a) {
    const void* p = *a;
    return h2::rd<uint32_t>(p, 0xC) & 0x10u;
}

} // namespace h2::impl

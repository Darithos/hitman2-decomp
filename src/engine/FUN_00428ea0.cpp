// FUN_00428ea0 -- 0x00428EA0 -- (geombuffer.cpp) a setter: stores its one stack argument into the global dword 0x006A844C and returns it.
// Referenced only as a data dword (0x0063F5BC, inside the table at 0x0063F598): no direct caller. ECX and EDX are never read, `RET 4`:
//
//   uint32_t __stdcall FUN_00428ea0(uint32_t a);    // (a thiscall caller through the table would pass an unread ECX: same bytes)
//
//   mov eax,[esp+4] ; mov [0x006A844C],eax ; ret 4      EAX = a
//
// Declared `__fastcall(ecx, edx, a)` (rule (n)): same stack argument, same RET 4. Verified in tests/lab/FUN_00428ea0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428ea0(void* /*ecx*/, void* /*edx*/, uint32_t a) {
    h2::gset<uint32_t>(0x006A844C, a);
    return a;
}

} // namespace h2::impl
